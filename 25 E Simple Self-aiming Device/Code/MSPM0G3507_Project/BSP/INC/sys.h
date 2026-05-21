#ifndef __sys_h
#define __sys_h 

#include "empty.h"
#include "ti_msp_dl_config.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "math.h"

#include "pwm.h"
#include "board.h"
#include "button.h"

#include "OLED.h"
#include "OLED_Font.h"
#include "sys.h"
#include "pid.h"
#include "hw_encoder.h"
#include "mid_timer.h"
extern int num_stant;
void Sys_Init(void);
void sys_body(void);


#endif