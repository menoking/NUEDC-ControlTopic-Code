#ifndef	__broad_h
#define __broad_h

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
extern uint8_t  recv0_buff[20];
extern uint8_t  recv0_flag ;


extern uint16_t ADC_VALUE[20];

void board_init(void);

void delay_us(unsigned long __us);
void delay_ms(unsigned long ms);
void delay_1us(unsigned long __us);
void delay_1ms(unsigned long ms);

void uart0_send_char(char ch);
void uart0_send_string(char* str);



#endif
