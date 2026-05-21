#include "pwm.h"

void pwm_init(void)
{
    DL_TimerG_setCaptureCompareValue(PWM_0_INST,  0, GPIO_PWM_0_C0_IDX);
    DL_TimerG_setCaptureCompareValue(PWM_0_INST,  0, GPIO_PWM_0_C1_IDX);
}
void R_pwm(int16_t pwm)
{
    if (pwm < 0) pwm = 0;
    DL_TimerG_setCaptureCompareValue(PWM_0_INST,  pwm, GPIO_PWM_0_C0_IDX);
}

void L_pwm(int16_t pwm)
{
    if (pwm < 0) pwm = 0;
    DL_TimerG_setCaptureCompareValue(PWM_0_INST,  pwm, GPIO_PWM_0_C1_IDX);
}