# ====================================================================================
# 立创·庐山派-K230-CanMV - 视觉伺服PID控制系统
#
# 版本: V6.0 - 视觉增强与双轴驱动融合版
#
# 核心功能:
#   - 【移植】视觉算法: 采用cv_lite高速检测，并融合“透视变换”与“对边中点连线交点法”
#     两种高精度中心点算法，形成三级降级策略，大幅提升抗畸变能力。
#   - 【移植】性能优化: 引入动态ROI（感兴趣区域），在锁定目标后显著提升追踪速度和抗干扰能力。
#   - 驱动框架: 集成PID闭环控制与ZDT电机UART通信协议。
#   - 硬件通信: 【采纳】使用独立的UART2和UART3双通道，稳定驱动两个电机。
#   - 稳定性: 保留时间滤波算法，对最终坐标进行平滑处理。
# ====================================================================================

# 导入所有必需的库
import time, os, sys
import math
import cv_lite                 # 导入cv_lite硬件加速扩展模块，用于高速图像处理
import ulab.numpy as np        # 导入numpy库，用于高效的数学和矩阵运算
from media.sensor import * # 从media库导入摄像头相关功能
from media.display import * # 从media库导入显示相关功能
from media.media import * # 从media库导入媒体管理器
from machine import UART, FPIOA, Pin # 从machine库导入UART、引脚复用和GPIO功能
import image                     # 导入核心的图像处理模块

# ====================================================================================
# 1. 电机控制与通信模块 (采纳 untitled_13(2).py 的双UART方案)
# ====================================================================================

fpioa = FPIOA()

LASER_PIN = 33  # 定义控制激光笔电源的GPIO引脚
FLAG_PIN = 53

key = Pin(53, Pin.IN, Pin.PULL_DOWN)

# 初始化UART3用于y轴电机
fpioa.set_function(50, FPIOA.UART3_TXD)
fpioa.set_function(51, FPIOA.UART3_RXD)
yuart = UART(UART.UART3, baudrate=115200, bits=UART.EIGHTBITS, parity=UART.PARITY_NONE, stop=UART.STOPBITS_ONE)

# 初始化UART2用于x轴电机
fpioa.set_function(36, FPIOA.UART4_TXD)
fpioa.set_function(37, FPIOA.UART4_RXD)
xuart = UART(UART.UART4, baudrate=115200, bits=UART.EIGHTBITS, parity=UART.PARITY_NONE, stop=UART.STOPBITS_ONE)

# 为每个电机创建独立的数据缓冲区
xdata = bytearray(13)
ydata = bytearray(13)
zero = bytearray(5)
# 全局位置变量
x_num=0
y_num=0
now_x_data=0
now_y_data=0
flag=0
nums=0
all_x_num=0
stand = 20
speed =3000
switch=0
xsetpoint=253
ysetpoint=160
# X轴的独立发送函数
def x_send_motor_command(addr: int, dir: int, vel: int, acc: int, clk: int) -> None:
    xdata[0] = addr & 0xFF; xdata[1] = 0xFD; xdata[2] = dir & 0xFF
    xdata[3] = (vel >> 8) & 0xFF; xdata[4] = vel & 0xFF; xdata[5] = acc & 0xFF
    xdata[6] = (clk >> 24) & 0xFF; xdata[7] = (clk >> 16) & 0xFF
    xdata[8] = (clk >> 8) & 0xFF; xdata[9] = clk & 0xFF
    xdata[10] = 0x00; xdata[11] = 0x00; xdata[12] = 0x6B
    xuart.write(xdata)

# Y轴的独立发送函数
def y_send_motor_command(addr: int, dir: int, vel: int, acc: int, clk: int) -> None:
    ydata[0] = addr & 0xFF; ydata[1] = 0xFD; ydata[2] = dir & 0xFF
    ydata[3] = (vel >> 8) & 0xFF; ydata[4] = vel & 0xFF; ydata[5] = acc & 0xFF
    ydata[6] = (clk >> 24) & 0xFF; ydata[7] = (clk >> 16) & 0xFF
    ydata[8] = (clk >> 8) & 0xFF; ydata[9] = clk & 0xFF
    ydata[10] = 0x00; ydata[11] = 0x00; ydata[12] = 0x6B
    yuart.write(ydata)

def zero_command() -> None:

    zero[0] = 0x02  # 确保是单字节
    zero[1] = 0x9A         # 功能码
    zero[2] = 0x00 & 0xFF
    zero[3] = 0x00
    zero[4] = 0x6B
    yuart.write(zero)

# 封装好的X轴控制函数，处理相对运动方向
def X_pos_control( vel: int, acc: int, clk: int) -> None:
    if clk>0:
        x_send_motor_command(1,0,vel,acc,clk)
    else :
        clk=-1*clk
        x_send_motor_command(1,1,vel,acc,clk)

# 封装好的Y轴控制函数，处理相对运动方向
def Y_pos_control( vel: int, acc: int, clk: int) -> None:
    if clk>0:
        y_send_motor_command(2,1,vel,acc,clk)
    else :
        clk=-1*clk
        y_send_motor_command(2,0,vel,acc,clk)

# ====================================================================================
# 2. PID 控制器类 (无修改)
# ====================================================================================
class PIDHandleTypeDef:
    def __init__(self, Kp, Ki, Kd,setpoint):
        self.Kp = Kp
        self.Ki = Ki
        self.Kd = Kd
        self.setpoint = setpoint
        self.previous_error = 0
        self.previous_output = 0

    def pid_set_setpoint(self, setpoint) -> None:
        self.setpoint = setpoint

    def pid_compute(self, measured_value) -> int:
         error =self.setpoint -measured_value
         delta_error = error - self.previous_error

         delta_output = self.Kp * delta_error + self.Ki * error + self.Kd * (delta_error - self.previous_error)

         output = self.previous_output + delta_output

         self.previous_error = error
         self.previous_output = output

         return int(output)


# ====================================================================================
# 3. 视觉识别工具函数 (移植自鲁棒性增强版)
# ====================================================================================
def calculate_center(points):
    if not points: return None
    return (int(sum(p[0] for p in points)/len(points)), int(sum(p[1] for p in points)/len(points)))

def sort_corners(corners):
    center = calculate_center(corners)
    if not center: return []
    sorted_corners = sorted(corners, key=lambda p: math.atan2(p[1]-center[1], p[0]-center[0]))
    if len(sorted_corners) == 4:
        left_top = min(sorted_corners, key=lambda p: p[0]+p[1])
        index = sorted_corners.index(left_top)
        sorted_corners = sorted_corners[index:] + sorted_corners[:index]
    return sorted_corners

def get_perspective_matrix(src_pts, dst_pts):
    try: return image.get_perspective_transform(src_pts, dst_pts)
    except Exception: return None

def transform_points(points, matrix):
    transformed = []
    for (x,y) in points:
        src = np.array([x,y,1], dtype=np.float)
        dst = matrix @ src
        if abs(dst[2]) > 1e-8:
            transformed.append((dst[0]/dst[2], dst[1]/dst[2]))
    return transformed

def find_centroid_from_midpoints(corners_tuple):
    if len(corners_tuple) != 4: return None
    corners = list(corners_tuple)
    center_x = sum(p[0] for p in corners) / 4.0
    center_y = sum(p[1] for p in corners) / 4.0
    corners.sort(key=lambda p: math.atan2(p[1] - center_y, p[0] - center_x))
    p0, p1, p2, p3 = corners[0], corners[1], corners[2], corners[3]
    m01 = ((p0[0]+p1[0])/2,(p0[1]+p1[1])/2); m23 = ((p2[0]+p3[0])/2,(p2[1]+p3[1])/2)
    m12 = ((p1[0]+p2[0])/2,(p1[1]+p2[1])/2); m30 = ((p3[0]+p0[0])/2,(p3[1]+p0[1])/2)
    D = (m01[0]-m23[0])*(m12[1]-m30[1])-(m01[1]-m23[1])*(m12[0]-m30[0])
    if D == 0: return None
    t = ((m01[0]-m12[0])*(m12[1]-m30[1])-(m01[1]-m12[1])*(m12[0]-m30[0]))/D
    return (int(m01[0]+t*(m23[0]-m01[0])), int(m01[1]+t*(m23[1]-m01[1])))

# ====================================================================================
# 4. 运动控制 (修正版，实现双轴控制)
# ====================================================================================
def sport()-> None:
    global x_num,flag,all_x_num,switch
    if switch==1:
        if flag==0:
            all_x_num = all_x_num + x_num
            if all_x_num >= 1600:
               x_num=-40
            if all_x_num <= -1600:
               x_num=40
            X_pos_control(100, 0, x_num)
    message = "%d" % (switch)
    print(message)

def PID_sport(xpid:PIDHandleTypeDef,ypid:PIDHandleTypeDef,x:int, y: int)-> None:

    global x_num, y_num,flag,nums,switch
    if switch==1:
        flag=1
        x_pid_resaut = xpid.pid_compute(x)
        x_num = x_pid_resaut
        X_pos_control(200, 0, x_num)

        y_pid_resaut = ypid.pid_compute(y)
        y_num = y_pid_resaut
        Y_pos_control(100, 0, y_num)
    #    if x_num==0 and y_num==0 and nums==1:
    #        return
        if x_num==0 and y_num==0:
    #        if nums==1:
            Pin(LASER_PIN, Pin.OUT, value=1)
    #        else :
    #            nums= nums+1

# ====================================================================================
# 5. 主系统类 (移植自鲁棒性增强版)
# ====================================================================================
class AimingSystem:
    def __init__(self):
        self.sensor = None
        self.target_coords = None
        self.PROC_WIDTH, self.PROC_HEIGHT = 480, 320 # 采用更适合目标大小的分辨率
        self.DISP_WIDTH, self.DISP_HEIGHT = 800, 480
        self.offset_x = (self.DISP_WIDTH - self.PROC_WIDTH) // 2
        self.offset_y = (self.DISP_HEIGHT - self.PROC_HEIGHT) // 2
        self.smoothed_center = None
        self.filter_alpha = 1

        fpioa.set_function(LASER_PIN, FPIOA.GPIO33)
        # 创建激光笔的Pin对象，设置为输出模式，并默认开启
        Pin(LASER_PIN, Pin.OUT, value=0)#激光笔

        # --- 【移植】优化的视觉算法参数 ---
        self.canny_thresh1 = 20
        self.canny_thresh2 = 70

        self.approx_epsilon = 0.08
        self.area_min_ratio = 0.01
        self.max_angle_cos = 60
        self.gaussian_blur_size = 11
        self.MIN_AREA = 1000
        self.MAX_AREA = 100000
        self.MIN_ASPECT_RATIO = 0.5
        self.MAX_ASPECT_RATIO = 6.0
        self.RECT_WIDTH = 210
        self.RECT_HEIGHT = 95

    def initialize_hardware(self):
        self.sensor = Sensor()
        self.sensor.reset()
        self.sensor.set_framesize(width=self.PROC_WIDTH, height=self.PROC_HEIGHT)
        self.sensor.set_pixformat(Sensor.RGB565)
        Display.init(Display.ST7701, width=self.DISP_WIDTH, height=self.DISP_HEIGHT, to_ide=True)
        MediaManager.init()
        self.sensor.run()
        print("系统初始化完成。")

    # 【移植】核心优化函数
    def find_target(self, img):
        search_roi = None
        if self.target_coords:
            roi_size = 150 # 定义ROI的边长
            roi_x = max(0, self.smoothed_center[0] - roi_size // 2)
            roi_y = max(0, self.smoothed_center[1] - roi_size // 2)
            roi_w = min(roi_size, self.PROC_WIDTH - roi_x)
            roi_h = min(roi_size, self.PROC_HEIGHT - roi_y)
            search_roi = (roi_x, roi_y, roi_w, roi_h)
            proc_img = img.copy(roi=search_roi)
        else:
            proc_img = img

        gray_img = proc_img.to_grayscale(copy=True)
        img_np = gray_img.to_numpy_ref()
        image_shape = [gray_img.height(), gray_img.width()]
        rects = cv_lite.grayscale_find_rectangles_with_corners(
            image_shape, img_np, self.canny_thresh1, self.canny_thresh2,
            self.approx_epsilon, self.area_min_ratio, self.max_angle_cos, self.gaussian_blur_size
        )

        best_rect_data = None
        min_area_diff = float('inf')
        for rect in rects:
            w, h, area = rect[2], rect[3], rect[2] * rect[3]
            if not (self.MIN_AREA < area < self.MAX_AREA): continue
            aspect_ratio = float(w) / h if h != 0 else 0
            if not (self.MIN_ASPECT_RATIO < aspect_ratio < self.MAX_ASPECT_RATIO): continue
            ideal_area = self.RECT_WIDTH * self.RECT_HEIGHT
            area_diff = abs(area - (ideal_area * (proc_img.width() * proc_img.height()) / (self.PROC_WIDTH * self.PROC_HEIGHT)))
            if area_diff < min_area_diff:
                min_area_diff = area_diff
                corners = [(rect[i], rect[i+1]) for i in range(4, 12, 2)]
                best_rect_data = {'rect': (rect[0], rect[1], w, h), 'corners': corners}

        if best_rect_data:
            sorted_corners = sort_corners(best_rect_data['corners'])
            if not sorted_corners: return None, None
            center_point = None
            virtual_rect = [(0, 0), (self.RECT_WIDTH, 0), (self.RECT_WIDTH, self.RECT_HEIGHT), (0, self.RECT_HEIGHT)]
            matrix = get_perspective_matrix(virtual_rect, sorted_corners)
            if matrix:
                virtual_center = (self.RECT_WIDTH / 2, self.RECT_HEIGHT / 2)
                mapped_center = transform_points([virtual_center], np.array(matrix))
                if mapped_center:
                    center_point = tuple(map(int, map(round, mapped_center[0])))
            if not center_point: center_point = find_centroid_from_midpoints(sorted_corners)
            if not center_point: center_point = calculate_center(sorted_corners)
            if search_roi:
                final_center = (center_point[0] + search_roi[0], center_point[1] + search_roi[1])
                final_rect = (best_rect_data['rect'][0] + search_roi[0], best_rect_data['rect'][1] + search_roi[1], best_rect_data['rect'][2], best_rect_data['rect'][3])
                return final_center, final_rect
            else:
                return center_point, best_rect_data['rect']
        return None, None

    def run(self):
        global now_x_data, now_y_data, x_num, y_num,xsetpoint,ysetpoint,switch
        self.initialize_hardware()
        display_img = image.Image(self.DISP_WIDTH, self.DISP_HEIGHT, image.RGB565)
        clock = time.clock()
        x_pid = PIDHandleTypeDef(0.9, 0.0002, 0.0, xsetpoint)
        y_pid = PIDHandleTypeDef(0.9, 0.0001, 0.00, ysetpoint)
        x_num=stand
        while True:
            clock.tick()
            os.exitpoint()

            if key.value() == 1:
                time.sleep(0.02)
                while key.value() == 1:
                    time.sleep(0.0001)
                zero_command()
                switch = 1
                message = "%d" % (switch)
                print(message)
                time.sleep(0.02)


            proc_img = self.sensor.snapshot()
            raw_center_point, found_rect = self.find_target(proc_img)
            if raw_center_point:
                if self.smoothed_center is None: self.smoothed_center = raw_center_point
                else:
                    sx, sy = self.smoothed_center
                    rx, ry = raw_center_point
                    alpha = self.filter_alpha
                    new_sx = sx * (1 - alpha) + rx * alpha
                    new_sy = sy * (1 - alpha) + ry * alpha
                    self.smoothed_center = (int(new_sx), int(new_sy))
            else:
                self.smoothed_center = None
            self.target_coords = self.smoothed_center
            display_img.clear()
            if self.target_coords:
                now_x_data, now_y_data = self.target_coords
                PID_sport(x_pid,y_pid,now_x_data, now_y_data)
                proc_img.draw_rectangle(found_rect, color=(0, 255, 0), thickness=2)
                proc_img.draw_cross(now_x_data, now_y_data, color=(0, 255, 0), size=20, thickness=2)
                coord_text = f"TGT:({now_x_data},{now_y_data})"
                proc_img.draw_string_advanced(proc_img.width() - 150, 10, 20, coord_text, color=(255, 255, 0))
            else:
                sport()
                proc_img.draw_string_advanced(10, 10, 20, "Searching Target...", color=(255, 165, 0))
            fps_text = f"FPS: {clock.fps():.1f}"
            proc_img.draw_string_advanced(10, 10, 20, fps_text, color=(255, 255, 255))
            display_img.draw_image(proc_img, self.offset_x, self.offset_y)
            Display.show_image(display_img)

    def cleanup(self):
        print("正在停止程序并释放资源...")
        if self.sensor: self.sensor.stop()
        Display.deinit(); MediaManager.deinit()
        xuart.deinit(); yuart.deinit()
        print("程序已退出，资源已释放。")

# --- 程序入口 ---
if __name__ == "__main__":
    system = AimingSystem()
    try:
        system.run()
    except Exception as e:
        print(f"程序运行出现异常: {e}")
    finally:
        system.cleanup()

