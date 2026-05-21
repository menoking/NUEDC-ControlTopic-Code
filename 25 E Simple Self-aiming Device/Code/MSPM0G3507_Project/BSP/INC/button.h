#ifndef __button_h
#define __button_h 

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

extern uint8_t a, b, c, d;
extern int H_NUM, z_com;

void key1(void);
void key2(void);
void key3(void);
void key4(void);
int Pid_h(void);

#endif