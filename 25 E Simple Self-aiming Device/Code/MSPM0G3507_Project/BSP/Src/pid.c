#include "pid.h"
#include <math.h>

PID_HandleTypeDef Line_pid;

#define speed 1500
#define turn_speed 1100
int i;
int ang, NUM;
int delay_num=6;
void PID_Init(PID_HandleTypeDef *S, float kp, float ki, float kd, char resetStateFlag)
{
    S->kp = kp;
    S->ki = ki;
    S->kd = kd;
    S->A0 = S->kp + S->ki + S->kd;
    S->A1 = (-S->kp) - ((float) 2.0f * S->kd);
    S->A2 = S->kd;
    if (resetStateFlag)
    {
        memset(S->state, 0, sizeof(S->state));
    }
}


void PID_SetSetpoint(PID_HandleTypeDef *pid, float setpoint)
{
    pid->setpoint = setpoint;
}

float PID_Compute(PID_HandleTypeDef *S, float input)
{
    int out;
    float in;
    in = S->setpoint - input;
    out = (S->A0 * in) + (S->A1 * S->state[0]) + (S->A2 * S->state[1]) + (S->state[2]);
    S->state[1] = S->state[0];
    S->state[0] = in;
    S->state[2] = out;
    if (out > S->OutputLimit)out = S->OutputLimit;
    return (out);
}
void  PID_SetOutputLimit(PID_HandleTypeDef* pid, float OutputLimit)        // 设置输出限幅
{

    pid->OutputLimit = OutputLimit;

}


void PID_initiate(void)
{
    PID_Init(&Line_pid, 16.5f, 0.0f, 18.0f, 1); // 初始化PID参数和采样时间
    PID_SetOutputLimit(&Line_pid, 4000.0f);          // 设置输出限幅
    PID_SetSetpoint(&Line_pid, 0.0f);              // 设置目标值
}

void PID_line(void)
{
	int huidu;
    if (b == 1)
    {
			huidu=Pid_h();
        i = PID_Compute(&Line_pid, huidu);
        if (huidu> 500)
        {
            ang = 1;
            NUM = delay_num;
        }
        else if (huidu < -500)
        {
            ang = 2;
            NUM = delay_num;
        }
        if (ang == 1 && NUM != 0)
        {
            pwm_init();
          R_pwm(0);
            L_pwm(turn_speed);
            NUM--;
            if (NUM == 0) ang = 0;
        }
        else if (ang == 2 && NUM != 0)
        {
            pwm_init();
					    R_pwm(turn_speed);
            L_pwm(0);
          
            NUM--;
            if (NUM == 0) ang = 0;
        }
        else
        {
            R_pwm(speed + i); //全速450
            L_pwm(speed - i);
        }
    }
}