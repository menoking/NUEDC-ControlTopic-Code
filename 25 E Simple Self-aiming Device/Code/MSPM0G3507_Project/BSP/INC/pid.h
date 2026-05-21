#ifndef __pid_h
#define __pid_h 

#include "empty.h"
#include <stdint.h>
#include <stdbool.h>
#define int32  int32_t
// PID控制器结构体
typedef struct {
    float A0;          /**< The derived gain, A0 = Kp + Ki + Kd . */
    float A1;          /**< The derived gain, A1 = -Kp - 2Kd. */
    float A2;          /**< The derived gain, A2 = Kd . */
    float state[3];    /**< The state array of length 3. */
    float kp;          /**< The proportional gain. */
    float ki;          /**< The integral gain. */
    float kd;          /**< The derivative gain. */
	float OutputLimit;
	float setpoint; 
} PID_HandleTypeDef;
extern PID_HandleTypeDef Line_pid;
extern int NUM,delay_num;
float PID_Compute(PID_HandleTypeDef *S, float input);
void PID_initiate(void);
void PID_line(void);

#endif