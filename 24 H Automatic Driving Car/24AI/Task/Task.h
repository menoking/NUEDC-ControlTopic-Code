#ifndef __TASK_H__
#define __TASK_H__

#include <math.h>

#include "empty.h"
#include "delay.h"
#include "PWM.h"
#include "key.h"
#include "OLED.h"
#include "atk_ms901m.h"
#include "Encoder.h"
#include "pid.h"
#include "Filter.h"
#include "Tracking.h"
#include "USART.h"

void Task_Init(void);
void Task_Select(void);
void Task1(void);
void Task2(void);
void Task3(void);
void Task4(void);

#endif