#include "Filter.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

//一阶互补滤波
// 定义滤波系数
#define ALPHA 0.1

// 全局变量，用于存储上一次滤波后的角度
float previousFilteredAngle = 0.0f;

// 互补滤波器函数
float ComplementaryFilter(float newAngle) 
{
    // 应用互补滤波公式
    float filteredAngle = ALPHA * newAngle + (1 - ALPHA) * previousFilteredAngle;
    
    // 更新上一次滤波后的角度
    previousFilteredAngle = filteredAngle;
    
    return filteredAngle;
}


//卡尔曼滤波器
void KalmanFilter_Init(KalmanFilter* kf, float q, float r, float initial_value,float p,float k) 
{
    kf->q = q;
    kf->r = r;
    kf->x = initial_value;
    kf->p = p;
    kf->k = k;
}

float KalmanFilter_Update(KalmanFilter* kf, float measurement) 
{
    // 预测步骤
    kf->p += kf->q;

    // 更新步骤
    kf->k = kf->p / (kf->p + kf->r);
    kf->x += kf->k * (measurement - kf->x);
    kf->p *= (1.0f - kf->k);

    return kf->x;
}





