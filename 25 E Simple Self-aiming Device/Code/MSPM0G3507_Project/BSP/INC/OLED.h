#ifndef __OLED_h
#define __OLED_h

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
#include "stdlib.h"
#include "OLED_Font.h"

#ifndef u8
    #define u8 uint8_t
#endif

#ifndef u16
    #define u16 uint16_t
#endif

#ifndef u32
    #define u32 uint32_t
#endif

//-----------------OLED端口定义----------------

#define OLED_SCL_Clr() DL_GPIO_clearPins(OLED_O_SCL_PORT,OLED_O_SCL_PIN)//SCL
#define OLED_SCL_Set() DL_GPIO_setPins(OLED_O_SCL_PORT,OLED_O_SCL_PIN)

#define OLED_SDA_Clr() DL_GPIO_clearPins(OLED_O_SDA_PORT,OLED_O_SDA_PIN)//DIN
#define OLED_SDA_Set() DL_GPIO_setPins(OLED_O_SDA_PORT,OLED_O_SDA_PIN)

//#define OLED_RES_Clr() GPIO_ResetBits(GPIOA,GPIO_Pin_2)//RES
//#define OLED_RES_Set() GPIO_SetBits(GPIOA,GPIO_Pin_2)


#define OLED_CMD  0 //写命令
#define OLED_DATA 1 //写数据

void OLED_ClearPoint(u8 x, u8 y);
void OLED_ColorTurn(u8 i);
void OLED_DisplayTurn(u8 i);

void OLED_Init(void);
void OLED_Clear(void);
void OLED_Display_On(void);
void OLED_Display_Off(void);
void OLED_Set_Pos(uint8_t x, uint8_t y);
void OLED_On(void);
void OLED_ShowNum(uint8_t x, uint8_t y, unsigned int num, uint8_t len, uint8_t size2, uint8_t Color_Turn);
void OLED_Showdecimal(uint8_t x, uint8_t y, float num, uint8_t z_len, uint8_t f_len, uint8_t size2, uint8_t Color_Turn);
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t Char_Size, uint8_t Color_Turn);
void OLED_ShowString(uint8_t x, uint8_t y, char *chr, uint8_t Char_Size, uint8_t Color_Turn);
void OLED_ShowCHinese(uint8_t x, uint8_t y, uint8_t no, uint8_t Color_Turn);
void OLED_DrawBMP(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint8_t   *BMP, uint8_t Color_Turn);
void OLED_HorizontalShift(uint8_t direction);
void OLED_Some_HorizontalShift(uint8_t direction, uint8_t start, uint8_t end);
void OLED_VerticalAndHorizontalShift(uint8_t direction);
void OLED_DisplayMode(uint8_t mode);
void OLED_IntensityControl(uint8_t intensity);

#endif

