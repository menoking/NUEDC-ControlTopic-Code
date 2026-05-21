#include "Task.h"

#define deflectionangle 39

#define TimerCompensation1 45  //10ms
#define TimerCompensation2 45  //10ms

//角度补偿
#define DistanceTarget1  69    //cm  //编码器测距
#define DistanceTarget2  68   //cm  
// #define EncoderTarget1   500  //编码器目标值
// #define EncoderTarget2   500  
//巡线补偿
#define Gray_Target      3     //当N个灰度扫到时拉回
#define Gray_Speed       300    //拉回强度

//不固定轮子
//前两问
#define ATK_P      46
#define ATK_I      0//-0.07//0.05能走但有时脱轨//5.6反方向//-0.05 good
#define ATK_D      78
#define Track_P    80
#define Track_I     0// 或者尝试 -0.16//-0.15Track_I 为-0.15时，可以而且轮子间歇性抖动减小了//0.05可以但是轮子间歇性抖动，转动
#define Track_D    10

//第三问
#define ATK_P_3      25
#define ATK_I_3      -0.07
#define ATK_D_3      3
#define Track_P_3    60
#define Track_I_3    0
#define Track_D_3    10


//第四问
#define TimerCompensation3 45  //100ms
#define TimerCompensation4 40  //100ms

//角度补偿
#define DistanceTarget3  68     //cm  //编码器测距
#define DistanceTarget4  70     //cm  

//巡线补偿
#define Gray_Target1      3     //当N个灰度扫到时拉回
#define Gray_Speed1       300    //拉回强度

#define ATK_P_4    25
#define ATK_I_4    -0.07//0.05能走但有时脱轨//5.6反方向//-0.05 good
#define ATK_D_4    3
#define Track_P_4  60
#define Track_I_4  0
#define Track_D_4  10//new

//注：完成一项任务记得清除按键开始位

atk_ms901m_attitude_data_t attitude_dat;//ATKIMU数据结构体
KalmanFilter kalman;//卡尔曼滤波结构体

uint32_t Timer_100ms;

/******************运动控制******************/
int32_t LeftPWM,RightPWM;
PID_Parameter ATK_LeftPID,ATK_RightPID,Track_PID;
PID_Parameter ATK_LeftPID_3,ATK_RightPID_3,Track_PID_3;
PID_Parameter ATK_LeftPID_4,ATK_RightPID_4,Track_PID_4;
/*******************************************/

void OLED_Show(void)
{
    OLED_Clear();

    //按键模式切换
    OLED_ShowString(0,0,"Mode:",OLED_6X8);
    OLED_ShowNum(40,0,TaskMode,1,OLED_6X8);
    OLED_ShowString(50,0,"Start:",OLED_6X8);
    OLED_ShowNum(100,0,TaskStart,1,OLED_6X8);

    //显示ATKIMU数据
    OLED_ShowString(0,8,"ATK:",OLED_6X8);
    OLED_ShowFloatNum(30,8,attitude_dat.yaw + 180,3,2,OLED_6X8);

    // //显示速度信息
    // OLED_ShowString(0,16,"Encoder:",OLED_6X8);
    // OLED_ShowSignedNum(50,16,EncoderCounter,4,OLED_6X8);
    // OLED_ShowString(55,16,"Right:",OLED_6X8);
    // OLED_ShowFloatNum(95,16,Motor2_Speed,3,1,OLED_6X8);

    // //显示里程信息
    // OLED_ShowString(0,24,"Dis:",OLED_6X8);
    // OLED_ShowFloatNum(30,24,Measure_Distance,3,2,OLED_6X8);
    
    OLED_Update();
}

void Task_Init(void)
{
    /**************中断管理****************/
    //清除定时器中断标志
    NVIC_ClearPendingIRQ(TIMER_1_INST_INT_IRQN);
    //使能定时器中断
    NVIC_EnableIRQ(TIMER_1_INST_INT_IRQN);

    //清除定时器中断标志
    NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    //使能定时器中断
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    //定时器A开始计数
    DL_TimerA_startCounter(TIMER_0_INST);
    //使能编码器中断
    NVIC_EnableIRQ(Encoder_INT_IRQN);
    /*************************************/

    /**************PID参数设置***************/
    PID_SetParameter(ATK_P,ATK_I,ATK_D,&ATK_LeftPID);
    PID_SetParameter(ATK_P,ATK_I,ATK_D,&ATK_RightPID);
    PID_SetParameter(Track_P,Track_I,Track_D,&Track_PID);

    PID_SetParameter(ATK_P_3,ATK_I_3,ATK_D_3,&ATK_LeftPID_3);
    PID_SetParameter(ATK_P_3,ATK_I_3,ATK_D_3,&ATK_RightPID_3);
    PID_SetParameter(Track_P_3,Track_I_3,Track_D_3,&Track_PID_3);

    //第四问单独设置pid
    PID_SetParameter(ATK_P_4,ATK_I_4,ATK_D_4,&ATK_LeftPID_4);
    PID_SetParameter(ATK_P_4,ATK_I_4,ATK_D_4,&ATK_RightPID_4);
    PID_SetParameter(Track_P_4,Track_I_4,Track_P_4,&Track_PID_4);
    /**************************************/

    /**************滤波控制***************/
    KalmanFilter_Init(&kalman,0.01, 0.1, 180.0, 1.0, 0.0);
    /*************************************/

    /**************功能控制****************/
    BEEP_OFF();
    atk_ms901m_uart_init();
    OLED_Init();//硬IIC控制OLED
    Moter_Start();//包含PWM相关的定时器开启和中断管理
    /*************************************/
}

void Task_Select(void)
{
    KEY_PROC();//按键处理
    OLED_Show();
    switch(TaskMode)
    {
        case 1:
            if(TaskStart)
            {
                Task1();
                TaskStart = 0;
            }
        break;
        case 2:
            if(TaskStart)
            {
                Task2();
                TaskStart = 0;
            }
        break;
        case 3:
            if(TaskStart)
            {
                Task3();
                TaskStart = 0;
            }
        break;
        case 4:
            if(TaskStart)
            {
                Task4();
                TaskStart = 0;
            }
        break;
        default:
        break;
    }
}

void Task1(void)
{
    uint16_t Gray_origin;
    int Gray_Sum;
    static bool AngleCollect = true;//是否采集角度信息
    float FirstAngle;//进入任务时的角度
    
    int32_t DifferentialPWM, BasicPWM = 300;//差速控制, 基本速度


    if(AngleCollect)
    {
        FirstAngle = (float)((int32_t)attitude_dat.yaw + 180);
        AngleCollect = false;
    }
    
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_Sum = Track_SumTwelve(Gray_origin);

        LeftPWM = BasicPWM - PID_Position(ComplementaryFilter((float)((int32_t)attitude_dat.yaw + 180)), FirstAngle, &ATK_LeftPID);
        RightPWM = BasicPWM + PID_Position(ComplementaryFilter((float)((int32_t)attitude_dat.yaw + 180)), FirstAngle, &ATK_RightPID);

        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum < 1);
    Motor_SetSpeed_BothWheel_Stop();
    for(int i = 0; i < 2; i++)
    {
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(200);
    }
}

//第二问
void Task2(void)
{
    uint16_t Gray_origin;
    float Gray_weight;
    int Gray_Sum;
    int32_t DifferentialPWM, BasicPWM = 300;//差速控制, 基本速度
    
    PID_Parameter Temp_PID;
    
    float FirstAngle, RSTAnalog;//进入任务时的角度,上电角度
    //以下变量处理角度突变问题
    float NowAngle;

    //记录初始角
    FirstAngle = (float)((int32_t)attitude_dat.yaw + 180);

    PID_SetParameter(ATK_P,ATK_I,ATK_D,&Temp_PID);

    //直线走
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_Sum = Track_SumTwelve(Gray_origin);
        NowAngle = (float)((int32_t)attitude_dat.yaw + 180);   

        LeftPWM = BasicPWM - PID_Position(ComplementaryFilter(NowAngle), FirstAngle, &ATK_LeftPID);
        RightPWM = BasicPWM + PID_Position(ComplementaryFilter(NowAngle), FirstAngle, &ATK_RightPID);

        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum < 1);
    Motor_SetSpeed_BothWheel_Stop();
    for(int i = 0; i < 2; i++)
    {
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(200);
    }

    //B->C
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_weight = Tracks_GrayJudgementTwelve(Gray_origin);
        Gray_Sum = Track_SumTwelve(Gray_origin);
        DifferentialPWM = PID_Position(Gray_weight, 0, &Track_PID);
        LeftPWM = BasicPWM + DifferentialPWM;
        RightPWM = BasicPWM - DifferentialPWM;
        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum > 0);
    Motor_SetSpeed_BothWheel_Stop();
    for(int i = 0; i < 2; i++)
    {
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(200);
    }

    //C->D
    //记录初始角
    FirstAngle = FirstAngle;
    //FirstAngle = (float)((int32_t)attitude_dat.yaw + 180);
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_Sum = Track_SumTwelve(Gray_origin);
        
        NowAngle = (float)((int32_t)attitude_dat.yaw + 180);

        if(NowAngle <= 180)NowAngle = 180 - NowAngle;
        if(NowAngle > 180)NowAngle = 540 - NowAngle;

        LeftPWM = BasicPWM + PID_Position(ComplementaryFilter(NowAngle), FirstAngle, &Temp_PID);
        RightPWM = BasicPWM - PID_Position(ComplementaryFilter(NowAngle), FirstAngle, &Temp_PID);

        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum < 1);
    Motor_SetSpeed_BothWheel_Stop();
    for(int i = 0; i < 2; i++)
    {
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(200);
    }

    //D->A
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_weight = Tracks_GrayJudgementTwelve(Gray_origin);
        Gray_Sum = Track_SumTwelve(Gray_origin);
        DifferentialPWM = PID_Position(Gray_weight, 0, &Track_PID);
        LeftPWM = BasicPWM + DifferentialPWM;
        RightPWM = BasicPWM - DifferentialPWM;
        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum >= 1);
    Motor_SetSpeed_BothWheel_Stop();
    for(int i = 0; i < 2; i++)
    {
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(200);
    }

    Motor_SetSpeed_BothWheel_Stop();
}

//第三问
void Task3(void)
{
    uint16_t Gray_origin;
    float Gray_weight;
    int Gray_Sum;
    int32_t DifferentialPWM, BasicPWM = 300;//差速控制, 基本速度
    float FirstAngle, TargetAngle;//进入任务时的角度

    PID_Parameter Temp_PID;

    //以下变量处理角度突变问题
    float NowAngle;

    PID_SetParameter(ATK_P_3,ATK_I_3,ATK_D_3,&Temp_PID);

    //记录初始角
    FirstAngle = (float)((int32_t)attitude_dat.yaw + 180);
    //定偏角180 - 39
    TargetAngle = FirstAngle - deflectionangle;

    Timer_100ms = 0;
    DL_TimerG_startCounter(TIMER_1_INST);//开启定时器1
    //右39度
    do
    {
        if(Timer_100ms > TimerCompensation1)
        {
            if(Measure_Distance > DistanceTarget1)
                TargetAngle = 180;
        }

        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_Sum = Track_SumTwelve(Gray_origin);

        LeftPWM = BasicPWM - PID_Position(ComplementaryFilter((float)((int32_t)attitude_dat.yaw + 180)), TargetAngle, &ATK_LeftPID_3);
        RightPWM = BasicPWM + PID_Position(ComplementaryFilter((float)((int32_t)attitude_dat.yaw + 180)), TargetAngle, &ATK_RightPID_3);

        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum < 1);
    DL_TimerG_stopCounter(TIMER_1_INST);//关闭定时器1
    Timer_100ms = 0;
    Motor_SetSpeed_BothWheel_Stop();
    BEEP_Toggle();
    LED1_TOGGLE();
    delay_ms(100);
    BEEP_Toggle();
    LED1_TOGGLE();

    //巡线
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_weight = Tracks_GrayJudgementTwelve(Gray_origin);
        Gray_Sum = Track_SumTwelve(Gray_origin);

        if(Gray_Sum > Gray_Target)
        {
            Motor_SetSpeed(LeftWheel,-Gray_Speed);
            Motor_SetSpeed(RightWheel,Gray_Speed);
            delay_ms(200);
        }

        DifferentialPWM = PID_Position(Gray_weight, 0, &Track_PID_3);
        LeftPWM = BasicPWM + DifferentialPWM;
        RightPWM = BasicPWM - DifferentialPWM;
        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum > 0);
    Motor_SetSpeed_BothWheel_Stop();
    BEEP_Toggle();
    LED1_TOGGLE();
    delay_ms(100);
    BEEP_Toggle();
    LED1_TOGGLE();
    
    TargetAngle = FirstAngle - deflectionangle;

    Motor1_Lucheng = 0;
    Motor2_Lucheng = 0;
    Measure_Distance = 0.0f;
    Timer_100ms = 0;
    DL_TimerG_startCounter(TIMER_1_INST);//开启定时器1

    //左39度
    do
    {
        if(Timer_100ms > TimerCompensation1)
        {
            if(Measure_Distance > DistanceTarget1)
                TargetAngle = 180;
        }
        
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_Sum = Track_SumTwelve(Gray_origin);

        NowAngle = (float)((int32_t)attitude_dat.yaw + 180);

        if(NowAngle <= 180)NowAngle = 180 - NowAngle;
        if(NowAngle > 180)NowAngle = 540 - NowAngle;

        LeftPWM = BasicPWM + PID_Position(ComplementaryFilter(NowAngle), TargetAngle, &Temp_PID);
        RightPWM = BasicPWM - PID_Position(ComplementaryFilter(NowAngle), TargetAngle, &Temp_PID);

        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum < 1);
    DL_TimerG_stopCounter(TIMER_1_INST);//关闭定时器1
    Timer_100ms = 0;
    Motor_SetSpeed_BothWheel_Stop();
    BEEP_Toggle();
    LED1_TOGGLE();
    delay_ms(100);
    BEEP_Toggle();
    LED1_TOGGLE();

    //巡线
    do
    {
        Gray_origin = Tracks_Sensor_GetTwelveValue();
        Gray_weight = Tracks_GrayJudgementTwelve(Gray_origin);
        Gray_Sum = Track_SumTwelve(Gray_origin);

        if(Gray_Sum > Gray_Target)
        {
            Motor_SetSpeed(LeftWheel,Gray_Speed);
            Motor_SetSpeed(RightWheel,-Gray_Speed);
            delay_ms(200);
        }

        DifferentialPWM = PID_Position(Gray_weight, 0, &Track_PID_3);
        LeftPWM = BasicPWM + DifferentialPWM;
        RightPWM = BasicPWM - DifferentialPWM;
        Motor_SetSpeed(LeftWheel,LeftPWM);
        Motor_SetSpeed(RightWheel,RightPWM);
    }while(Gray_Sum > 0);
    Motor_SetSpeed_BothWheel_Stop();
    BEEP_Toggle();
    LED1_TOGGLE();
    delay_ms(100);
    BEEP_Toggle();
    LED1_TOGGLE();

    Motor1_Lucheng = 0;
    Motor2_Lucheng = 0;
    Measure_Distance = 0.0f;

    Motor_SetSpeed_BothWheel_Stop();

}

void Task4(void)
{
    uint16_t Gray_origin;
    float Gray_weight;
    int Gray_Sum;
    int32_t DifferentialPWM, BasicPWM = 300;//差速控制, 基本速度
    float FirstAngle, TargetAngle;//进入任务时的角度

    PID_Parameter Temp_PID;

    //以下变量处理角度突变问题
    float NowAngle;

    PID_SetParameter(ATK_P_4,ATK_I_4,ATK_D_4,&Temp_PID);
    
    //记录初始角
    FirstAngle = (float)((int32_t)attitude_dat.yaw + 180);

    //循环四圈
    for(int i = 0; i < 4; i++)
    {
        //定偏角180 - 39
        TargetAngle = FirstAngle - deflectionangle;

        Timer_100ms = 0;
        DL_TimerG_startCounter(TIMER_1_INST);//开启定时器1
        //右39度
        do
        {
            if(Timer_100ms > TimerCompensation3)
            {
                if(Measure_Distance > DistanceTarget3)
                    TargetAngle = 180;
            }

            Gray_origin = Tracks_Sensor_GetTwelveValue();
            Gray_Sum = Track_SumTwelve(Gray_origin);

            // LeftPWM = BasicPWM - PID_Position(ComplementaryFilter((float)((int32_t)attitude_dat.yaw + 180)), TargetAngle, &ATK_LeftPID_4);
            // RightPWM = BasicPWM + PID_Position(ComplementaryFilter((float)((int32_t)attitude_dat.yaw + 180)), TargetAngle, &ATK_RightPID_4);
            LeftPWM = BasicPWM - PID_Position(KalmanFilter_Update(&kalman,(float)((int32_t)attitude_dat.yaw + 180)), TargetAngle, &ATK_LeftPID_4);
            RightPWM = BasicPWM + PID_Position(KalmanFilter_Update(&kalman,(float)((int32_t)attitude_dat.yaw + 180)), TargetAngle, &ATK_RightPID_4);

            Motor_SetSpeed(LeftWheel,LeftPWM);
            Motor_SetSpeed(RightWheel,RightPWM);
        }while(Gray_Sum < 1);
        DL_TimerG_stopCounter(TIMER_1_INST);//关闭定时器1
        Timer_100ms = 0;
        Motor_SetSpeed_BothWheel_Stop();
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(100);
        BEEP_Toggle();
        LED1_TOGGLE();

        //巡线
        do
        {
            Gray_origin = Tracks_Sensor_GetTwelveValue();
            Gray_weight = Tracks_GrayJudgementTwelve(Gray_origin);
            Gray_Sum = Track_SumTwelve(Gray_origin);

            if(Gray_Sum > Gray_Target1)
            {
                Motor_SetSpeed(LeftWheel,-Gray_Speed1);
                Motor_SetSpeed(RightWheel,Gray_Speed1);
                delay_ms(200);
            }

            DifferentialPWM = PID_Position(Gray_weight, 0, &Track_PID_4);
            LeftPWM = BasicPWM + DifferentialPWM;
            RightPWM = BasicPWM - DifferentialPWM;
            Motor_SetSpeed(LeftWheel,LeftPWM);
            Motor_SetSpeed(RightWheel,RightPWM);
        }while(Gray_Sum > 0);
        Motor_SetSpeed_BothWheel_Stop();
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(100);
        BEEP_Toggle();
        LED1_TOGGLE();
        
        TargetAngle = FirstAngle - deflectionangle;

        Motor1_Lucheng = 0;
        Motor2_Lucheng = 0;
        Measure_Distance = 0.0f;
        Timer_100ms = 0;
        DL_TimerG_startCounter(TIMER_1_INST);//开启定时器1

        //左39度
        do
        {
            if(Timer_100ms > TimerCompensation4)
            {
                if(Measure_Distance > DistanceTarget4)
                    TargetAngle = 180;
            }
            
            Gray_origin = Tracks_Sensor_GetTwelveValue();
            Gray_Sum = Track_SumTwelve(Gray_origin);

            NowAngle = (float)((int32_t)attitude_dat.yaw + 180);

            if(NowAngle <= 180)NowAngle = 180 - NowAngle;
            if(NowAngle > 180)NowAngle = 540 - NowAngle;

            // LeftPWM = BasicPWM + PID_Position(ComplementaryFilter(NowAngle), TargetAngle, &Temp_PID);
            // RightPWM = BasicPWM - PID_Position(ComplementaryFilter(NowAngle), TargetAngle, &Temp_PID);
            LeftPWM = BasicPWM + PID_Position(KalmanFilter_Update(&kalman,NowAngle), TargetAngle, &Temp_PID);
            RightPWM = BasicPWM - PID_Position(KalmanFilter_Update(&kalman,NowAngle), TargetAngle, &Temp_PID);

            Motor_SetSpeed(LeftWheel,LeftPWM);
            Motor_SetSpeed(RightWheel,RightPWM);
        }while(Gray_Sum < 1);
        DL_TimerG_stopCounter(TIMER_1_INST);//关闭定时器1
        Timer_100ms = 0;
        Motor_SetSpeed_BothWheel_Stop();
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(100);
        BEEP_Toggle();
        LED1_TOGGLE();

        //巡线
        do
        {
            Gray_origin = Tracks_Sensor_GetTwelveValue();
            Gray_weight = Tracks_GrayJudgementTwelve(Gray_origin);
            Gray_Sum = Track_SumTwelve(Gray_origin);

            if(Gray_Sum > Gray_Target1)
            {
                Motor_SetSpeed(LeftWheel,Gray_Speed1);
                Motor_SetSpeed(RightWheel,-Gray_Speed1);
                delay_ms(200);
            }

            DifferentialPWM = PID_Position(Gray_weight, 0, &Track_PID_4);
            LeftPWM = BasicPWM + DifferentialPWM;
            RightPWM = BasicPWM - DifferentialPWM;
            Motor_SetSpeed(LeftWheel,LeftPWM);
            Motor_SetSpeed(RightWheel,RightPWM);
        }while(Gray_Sum > 0);
        Motor_SetSpeed_BothWheel_Stop();
        BEEP_Toggle();
        LED1_TOGGLE();
        delay_ms(100);
        BEEP_Toggle();
        LED1_TOGGLE();

        Motor1_Lucheng = 0;
        Motor2_Lucheng = 0;
        Measure_Distance = 0.0f;

        ATK_LeftPID_4.Error = 0;
        ATK_LeftPID_4.Error_Last = 0;
        ATK_LeftPID_4.Error_Integration = 0;
        ATK_RightPID_4.Error = 0;
        ATK_RightPID_4.Error_Last = 0;
        ATK_RightPID_4.Error_Integration = 0;
        Track_PID_4.Error = 0;
        Track_PID_4.Error_Last = 0;
        Track_PID_4.Error_Integration = 0;
    }
    Motor_SetSpeed_BothWheel_Stop();

}

void TIMER_0_INST_IRQHandler(void)
{
    Key_Read();
    atk_ms901m_get_attitude(&attitude_dat, 100);//采集角度信息
    MEASURE_MOTORS_SPEED();//采集编码器计数
    //UPDATE_ENCODER();
}

void TIMER_1_INST_IRQHandler(void)
{
    Timer_100ms ++;
}

