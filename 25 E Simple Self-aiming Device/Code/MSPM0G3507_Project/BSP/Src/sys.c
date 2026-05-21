#include "sys.h"
int num_stant=1150;
void Sys_Init(void)
{
    pwm_init();
    OLED_Init();
    timer_init();
    encoder_init();
    PID_initiate();
    OLED_ShowCHinese(0, 0, 0, 0);
    OLED_ShowCHinese(24, 0, 1, 0);
}
void one(void)
{

}
void two(void)
{

}

void three(void)
{

}
void four(void)
{



}


void five(void)
{

}
void six(void)
{


}
void sys_body(void)
{
    unsigned int line_long;
	        line_long = a * num_stant;
    if (b == 1)
    {
        while ((Lmotor_encoder.all_count + Rmotor_encoder.all_count) / 2 < line_long)
        {
            OLED_ShowNum(0, 4, Lmotor_encoder.all_count, 8, 16, 0);
            OLED_ShowNum(0, 6, Rmotor_encoder.all_count, 8, 16, 0);
        }
        b = 0;
        pwm_init();
        encoder_realae();
    }
		OLED_ShowNum(0, 2, num_stant, 8, 16, 0);

}
//    if (b == 1)
//    {
//        switch (a)
//        {
//        case 1:
//            one();
//            break;
//        case 2:
//            two();
//            break;
//        case 3:
//            three();
//            break;
//        case 4:
//            four();
//            break;

//        case 5:
//            five();
//            break;

//        case 6:
//            six();
//            break;
//        }
//        a = 0;
//        b = 0;
//    }