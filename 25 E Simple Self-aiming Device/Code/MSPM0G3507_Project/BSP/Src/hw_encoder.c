#include "hw_encoder.h"

ENCODER_RES Rmotor_encoder;
ENCODER_RES Lmotor_encoder;

//编码器初始化
void encoder_init(void)
{
    //编码器引脚外部中断
    NVIC_ClearPendingIRQ(GPIOB_INT_IRQn);
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
}

//获取编码器的值
int get_encoder_count(ENCODER_RES *motor_encoder)
{
    return motor_encoder->count;
}
//获取编码器的方向
ENCODER_DIR get_encoder_dir(ENCODER_RES *motor_encoder)
{
    return motor_encoder->dir;
}

/******************************************************************
 * 函 数 说 明：获取实时编码器的值
 * 函 数 形 参：
 * 函 数 返 回：返回对应的编码器值
 * 作       者：LC
 * 备       注：
******************************************************************/
long long get_temp_encoder(ENCODER_RES *motor_encoder)
{
    return motor_encoder->temp_count;
}

//编码器数据更新
//请间隔一定时间更新
void encoder_update(void)
{
    if (b==1)
    {
        Rmotor_encoder.count = Rmotor_encoder.temp_count;
        Rmotor_encoder.all_count += Rmotor_encoder.count / 10 ;

        //确定方向
        Rmotor_encoder.dir = (Rmotor_encoder.count >= 0) ? FORWARD : REVERSAL;

        Rmotor_encoder.temp_count = 0;//编码器计数值清零

        Lmotor_encoder.count = Lmotor_encoder.temp_count;
        Lmotor_encoder.all_count += Lmotor_encoder.count / 10 ;
        //确定方向
        Lmotor_encoder.dir = (Lmotor_encoder.count >= 0) ? FORWARD : REVERSAL;

        Lmotor_encoder.temp_count = 0;//编码器计数值清零
    }
}


//外部中断处理函数
void GROUP1_IRQHandler(void)
{
    uint32_t gpio_status;
    NVIC_DisableIRQ(GPIOB_INT_IRQn);
    if (DL_GPIO_readPins(button_PORT, button_key1_PIN) == 0||
			DL_GPIO_readPins(button_PORT, button_key2_PIN) == 0|
		DL_GPIO_readPins(button_PORT, button_key3_PIN) == 0||
		DL_GPIO_readPins(button_PORT, button_key4_PIN) == 0)
    {
        delay_ms(20);
        key1();
        key2();
        key3();
        key4();
        delay_ms(20);
        DL_GPIO_clearInterruptStatus(button_PORT, button_key1_PIN | button_key2_PIN | button_key3_PIN | button_key4_PIN);
    }
		
		
    if (b==1)
    {
        //获取中断信号情况
        gpio_status = DL_GPIO_getEnabledInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_A1_PIN | GPIO_ENCODER_PIN_B1_PIN | GPIO_ENCODER_PIN_A2_PIN | GPIO_ENCODER_PIN_B2_PIN);
        //编码器A相上升沿触发
        if ((gpio_status & GPIO_ENCODER_PIN_A1_PIN) == GPIO_ENCODER_PIN_A1_PIN)
        {
            //如果在A相上升沿下，B相为低电平
            if (!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_B1_PIN))
            {
                Rmotor_encoder.temp_count--;
            }
            else
            {
                Rmotor_encoder.temp_count++;
            }

        }
        //编码器B相上升沿触发
        else if ((gpio_status & GPIO_ENCODER_PIN_B1_PIN) == GPIO_ENCODER_PIN_B1_PIN)
        {
            //如果在B相上升沿下，A相为低电平
            if (!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_A1_PIN))
            {
                Rmotor_encoder.temp_count++;
            }
            else
            {
                Rmotor_encoder.temp_count--;
            }
        }
        else if ((gpio_status & GPIO_ENCODER_PIN_A2_PIN) == GPIO_ENCODER_PIN_A2_PIN)
        {
            //如果在A相上升沿下，B相为低电平
            if (!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_B2_PIN))
            {
                Lmotor_encoder.temp_count--;
            }
            else
            {
                Lmotor_encoder.temp_count++;
            }


        }//编码器B相上升沿触发
        else if ((gpio_status & GPIO_ENCODER_PIN_B2_PIN) == GPIO_ENCODER_PIN_B2_PIN)
        {
            //如果在B相上升沿下，A相为低电平
            if (!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_A2_PIN))
            {
                Lmotor_encoder.temp_count++;
            }
            else
            {
                Lmotor_encoder.temp_count--;
            }
        }
        //清除状态
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_A1_PIN | GPIO_ENCODER_PIN_B1_PIN | GPIO_ENCODER_PIN_A2_PIN | GPIO_ENCODER_PIN_B2_PIN);
    }
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
}

void encoder_realae(void)
{
    Rmotor_encoder.all_count = 0;
    Rmotor_encoder.count = 0;
    Rmotor_encoder.temp_count = 0;
    Lmotor_encoder.all_count = 0;
    Lmotor_encoder.count = 0;
    Lmotor_encoder.temp_count = 0;

}