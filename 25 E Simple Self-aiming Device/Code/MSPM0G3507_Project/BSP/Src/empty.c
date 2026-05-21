#include "empty.h"

int main(void)
{
    board_init();
    Sys_Init();
    int  p;
    while (1)
    {
        sys_body();
    }
}


//void TIMER_0_INST_IRQHandler(void)
//{
//    if (FL_NUM > 0)
//    {
//        if (FL_NUM == 1)
//        {
//            DL_GPIO_setPins(F_L_PORT, F_L_L_PIN);
//            DL_GPIO_clearPins(F_L_PORT, F_L_F_PIN);
//        }
//        FL_NUM--;
//    }
//}