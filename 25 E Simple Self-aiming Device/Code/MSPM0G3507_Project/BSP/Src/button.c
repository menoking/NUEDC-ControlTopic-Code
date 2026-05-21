#include "button.h"

uint8_t a = 0, b = 0, c = 0, d = 0;
int H_NUM, OLD_NUM;

void key1(void)
{
    if (DL_GPIO_readPins(button_PORT, button_key1_PIN) == 0)
    {
        while (DL_GPIO_readPins(button_PORT, button_key1_PIN) == 0);
        a++;
        if (a > 5) a = 0;
        OLED_ShowNum(16, 0, a, 1, 16, 0);
    }
}

void key2(void)
{
    if (DL_GPIO_readPins(button_PORT, button_key2_PIN) == 0)
    {
        while (DL_GPIO_readPins(button_PORT, button_key2_PIN)  == 0);
        b = 1;
    }
}

void key3(void)
{
    if (DL_GPIO_readPins(button_PORT, button_key3_PIN) == 0)
    {
        while (DL_GPIO_readPins(button_PORT, button_key3_PIN) == 0);
        num_stant=num_stant+10;
    }
}
void key4(void)
{
    if (DL_GPIO_readPins(button_PORT, button_key4_PIN) == 0)
    {
        while (DL_GPIO_readPins(button_PORT, button_key4_PIN) == 0);
       num_stant=num_stant-10;
    }
}




int Pid_h(void)
{
    uint8_t num = 0;
		OLD_NUM=H_NUM;
    H_NUM = 0;
    if (DL_GPIO_readPins(H_PIN_0_PORT, H_PIN_0_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 950;//450
    }
    if (DL_GPIO_readPins(H_PIN_1_PORT, H_PIN_1_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 840;//340
    }
    if (DL_GPIO_readPins(H_PIN_2_PORT, H_PIN_2_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 748;//248

    }
    if (DL_GPIO_readPins(H_PIN_3_PORT, H_PIN_3_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 175;//70

    }
    if (DL_GPIO_readPins(H_PIN_4_PORT, H_PIN_4_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 47;

    }
    if (DL_GPIO_readPins(H_PIN_5_PORT, H_PIN_5_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 24;

    }
    if (DL_GPIO_readPins(H_PIN_6_PORT, H_PIN_6_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM - 6;

    }
    if (DL_GPIO_readPins(H_PIN_7_PORT, H_PIN_7_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 6;
    }
    if (DL_GPIO_readPins(H_PIN_8_PORT, H_PIN_8_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 24;//16
    }
    if (DL_GPIO_readPins(H_PIN_9_PORT, H_PIN_9_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 47;//40
    }
    if (DL_GPIO_readPins(H_PIN_10_PORT, H_PIN_10_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 175;//75

    }
    if (DL_GPIO_readPins(H_PIN_11_PORT, H_PIN_11_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 748;

    }
    if (DL_GPIO_readPins(H_PIN_12_PORT, H_PIN_12_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 840;
    }
    if (DL_GPIO_readPins(H_PIN_13_PORT, H_PIN_13_PIN) > 0)
    {
        num++;
        H_NUM = H_NUM + 950;
    }
    if (num == 0) 
		{
			NUM=delay_num;
			return OLD_NUM;
		}
    if (num > 3)
    {
						NUM=delay_num;
        if (H_NUM > 0)
					
            return 1000;
        else return -1000;
    }
    else
    {
        H_NUM = H_NUM / num;
        return H_NUM;
    }
}