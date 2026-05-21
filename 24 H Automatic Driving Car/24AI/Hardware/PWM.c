#include "ti_msp_dl_config.h"
#include "PWM.h"
#include <stdlib.h>
#include "delay.h"

void PWM_Init(void)
{
	DL_TimerA_startCounter(PWM_MOTOR_INST);//开始计数
	DL_TimerA_setCaptureCompareValue(PWM_MOTOR_INST, 0, GPIO_PWM_MOTOR_C0_IDX);
	DL_TimerA_setCaptureCompareValue(PWM_MOTOR_INST, 0, GPIO_PWM_MOTOR_C1_IDX);
	DL_GPIO_clearPins(GPIO_MOTOR_PORT,GPIO_MOTOR_AIN1_PIN | GPIO_MOTOR_AIN2_PIN| \
					  GPIO_MOTOR_BIN1_PIN | GPIO_MOTOR_BIN2_PIN);
}

//开启电机
void Moter_Start(void)
{
	PWM_Init();
}


//自由滑行
void Motor_SetSpeed_BothWheel_Free(void)
{
	DL_GPIO_clearPins(GPIO_MOTOR_PORT,GPIO_MOTOR_AIN1_PIN | GPIO_MOTOR_AIN2_PIN| \
						  GPIO_MOTOR_BIN1_PIN | GPIO_MOTOR_BIN2_PIN);
}
//强制刹车
void Motor_SetSpeed_BothWheel_Stop(void)
{
	DL_GPIO_setPins(GPIO_MOTOR_PORT,GPIO_MOTOR_AIN1_PIN | GPIO_MOTOR_AIN2_PIN| \
						  GPIO_MOTOR_BIN1_PIN | GPIO_MOTOR_BIN2_PIN);
}

//调制速度
void Motor_SetSpeed(const uint16_t Wheel,int32_t Speed)
{
	uint32_t GPIO_Pin1,GPIO_Pin2;
	
	switch(Wheel)
	{
		case LeftWheel://左 A
			GPIO_Pin1 = GPIO_MOTOR_AIN1_PIN;
			GPIO_Pin2 = GPIO_MOTOR_AIN2_PIN;
			DL_TimerA_setCaptureCompareValue(PWM_MOTOR_INST,abs(Speed), \
											 GPIO_PWM_MOTOR_C0_IDX);
		break;
		case RightWheel://右 B
			GPIO_Pin1 = GPIO_MOTOR_BIN1_PIN;
			GPIO_Pin2 = GPIO_MOTOR_BIN2_PIN;
			DL_TimerA_setCaptureCompareValue(PWM_MOTOR_INST,abs(Speed), \
											 GPIO_PWM_MOTOR_C1_IDX);
		break;
		case LeftWheel | RightWheel://双
			GPIO_Pin1 = GPIO_MOTOR_AIN1_PIN | GPIO_MOTOR_BIN1_PIN;
			GPIO_Pin2 = GPIO_MOTOR_AIN2_PIN | GPIO_MOTOR_BIN2_PIN;
			DL_TimerA_setCaptureCompareValue(PWM_MOTOR_INST,abs(Speed), \
											 GPIO_PWM_MOTOR_C0_IDX);
			DL_TimerA_setCaptureCompareValue(PWM_MOTOR_INST,abs(Speed), \
											 GPIO_PWM_MOTOR_C1_IDX);
		break;
	}
	
	if(Speed > 0)
	{
		DL_GPIO_setPins(GPIO_MOTOR_PORT,GPIO_Pin1);
		DL_GPIO_clearPins(GPIO_MOTOR_PORT,GPIO_Pin2);
	}
	else if(Speed < 0)
	{
		DL_GPIO_clearPins(GPIO_MOTOR_PORT,GPIO_Pin1);
		DL_GPIO_setPins(GPIO_MOTOR_PORT,GPIO_Pin2);
	}
}