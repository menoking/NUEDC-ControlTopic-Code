#ifndef __FILTER_H__
#define __FILTER_H__

float ComplementaryFilter(float newAngle);

typedef struct {
    float q; // 过程噪声协方差
    float r; // 测量噪声协方差
    float x; // 估计值
    float p; // 估计值协方差
    float k; // 卡尔曼增益
} KalmanFilter;

/**
 * @brief 初始化卡尔曼滤波器
 * 
 * @param kf 卡尔曼滤波器结构体指针
 * @param q 过程噪声协方差
 * @param r 测量噪声协方差
 * @param initial_value 初始估计值
 */
void KalmanFilter_Init(KalmanFilter* kf, float q, float r, float initial_value,float p,float k);

/**
 * @brief 执行卡尔曼滤波器的预测和更新步骤
 * 
 * @param kf 卡尔曼滤波器结构体指针
 * @param measurement 当前测量值
 * @return float 过滤后的估计值
 */
float KalmanFilter_Update(KalmanFilter* kf, float measurement);

#endif