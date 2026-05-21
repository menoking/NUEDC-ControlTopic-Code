#ifndef   __PWM_H__
#define   __PWM_H__

#include <stdint.h>

#define LeftWheel  ((uint16_t)0x01)
#define RightWheel ((uint16_t)0x10)

//开启电机
void Moter_Start(void);
//自由滑行
void Motor_SetSpeed_BothWheel_Free(void);
//强制刹车
void Motor_SetSpeed_BothWheel_Stop(void);
//调制速度
void Motor_SetSpeed(const uint16_t Wheel,int32_t Speed);


#endif
