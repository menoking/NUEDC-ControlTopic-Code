/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     32000000



/* Defines for PWM_0 */
#define PWM_0_INST                                                         TIMG6
#define PWM_0_INST_IRQHandler                                   TIMG6_IRQHandler
#define PWM_0_INST_INT_IRQN                                     (TIMG6_INT_IRQn)
#define PWM_0_INST_CLK_FREQ                                             32000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_0_C0_PORT                                                 GPIOA
#define GPIO_PWM_0_C0_PIN                                         DL_GPIO_PIN_21
#define GPIO_PWM_0_C0_IOMUX                                      (IOMUX_PINCM46)
#define GPIO_PWM_0_C0_IOMUX_FUNC                     IOMUX_PINCM46_PF_TIMG6_CCP0
#define GPIO_PWM_0_C0_IDX                                    DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_0_C1_PORT                                                 GPIOA
#define GPIO_PWM_0_C1_PIN                                         DL_GPIO_PIN_22
#define GPIO_PWM_0_C1_IOMUX                                      (IOMUX_PINCM47)
#define GPIO_PWM_0_C1_IOMUX_FUNC                     IOMUX_PINCM47_PF_TIMG6_CCP1
#define GPIO_PWM_0_C1_IDX                                    DL_TIMER_CC_1_INDEX



/* Defines for TIMER_TICK */
#define TIMER_TICK_INST                                                  (TIMA0)
#define TIMER_TICK_INST_IRQHandler                              TIMA0_IRQHandler
#define TIMER_TICK_INST_INT_IRQN                                (TIMA0_INT_IRQn)
#define TIMER_TICK_INST_LOAD_VALUE                                       (3999U)



/* Defines for UART_0 */
#define UART_0_INST                                                        UART0
#define UART_0_INST_IRQHandler                                  UART0_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART0_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOA
#define GPIO_UART_0_TX_PORT                                                GPIOA
#define GPIO_UART_0_RX_PIN                                        DL_GPIO_PIN_11
#define GPIO_UART_0_TX_PIN                                        DL_GPIO_PIN_10
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM22)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM21)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM21_PF_UART0_TX
#define UART_0_BAUD_RATE                                                (115200)
#define UART_0_IBRD_4_MHZ_115200_BAUD                                        (2)
#define UART_0_FBRD_4_MHZ_115200_BAUD                                       (11)





/* Defines for O_SCL: GPIOA.17 with pinCMx 39 on package pin 10 */
#define OLED_O_SCL_PORT                                                  (GPIOA)
#define OLED_O_SCL_PIN                                          (DL_GPIO_PIN_17)
#define OLED_O_SCL_IOMUX                                         (IOMUX_PINCM39)
/* Defines for O_SDA: GPIOB.15 with pinCMx 32 on package pin 3 */
#define OLED_O_SDA_PORT                                                  (GPIOB)
#define OLED_O_SDA_PIN                                          (DL_GPIO_PIN_15)
#define OLED_O_SDA_IOMUX                                         (IOMUX_PINCM32)
/* Port definition for Pin Group button */
#define button_PORT                                                      (GPIOA)

/* Defines for key1: GPIOA.12 with pinCMx 34 on package pin 5 */
// pins affected by this interrupt request:["key1","key2","key3","key4"]
#define button_INT_IRQN                                         (GPIOA_INT_IRQn)
#define button_INT_IIDX                         (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define button_key1_IIDX                                    (DL_GPIO_IIDX_DIO12)
#define button_key1_PIN                                         (DL_GPIO_PIN_12)
#define button_key1_IOMUX                                        (IOMUX_PINCM34)
/* Defines for key2: GPIOA.14 with pinCMx 36 on package pin 7 */
#define button_key2_IIDX                                    (DL_GPIO_IIDX_DIO14)
#define button_key2_PIN                                         (DL_GPIO_PIN_14)
#define button_key2_IOMUX                                        (IOMUX_PINCM36)
/* Defines for key3: GPIOA.16 with pinCMx 38 on package pin 9 */
#define button_key3_IIDX                                    (DL_GPIO_IIDX_DIO16)
#define button_key3_PIN                                         (DL_GPIO_PIN_16)
#define button_key3_IOMUX                                        (IOMUX_PINCM38)
/* Defines for key4: GPIOA.18 with pinCMx 40 on package pin 11 */
#define button_key4_IIDX                                    (DL_GPIO_IIDX_DIO18)
#define button_key4_PIN                                         (DL_GPIO_PIN_18)
#define button_key4_IOMUX                                        (IOMUX_PINCM40)
/* Defines for PIN_0: GPIOA.8 with pinCMx 19 on package pin 54 */
#define H_PIN_0_PORT                                                     (GPIOA)
#define H_PIN_0_PIN                                              (DL_GPIO_PIN_8)
#define H_PIN_0_IOMUX                                            (IOMUX_PINCM19)
/* Defines for PIN_1: GPIOB.5 with pinCMx 18 on package pin 53 */
#define H_PIN_1_PORT                                                     (GPIOB)
#define H_PIN_1_PIN                                              (DL_GPIO_PIN_5)
#define H_PIN_1_IOMUX                                            (IOMUX_PINCM18)
/* Defines for PIN_2: GPIOB.4 with pinCMx 17 on package pin 52 */
#define H_PIN_2_PORT                                                     (GPIOB)
#define H_PIN_2_PIN                                              (DL_GPIO_PIN_4)
#define H_PIN_2_IOMUX                                            (IOMUX_PINCM17)
/* Defines for PIN_3: GPIOB.3 with pinCMx 16 on package pin 51 */
#define H_PIN_3_PORT                                                     (GPIOB)
#define H_PIN_3_PIN                                              (DL_GPIO_PIN_3)
#define H_PIN_3_IOMUX                                            (IOMUX_PINCM16)
/* Defines for PIN_4: GPIOB.2 with pinCMx 15 on package pin 50 */
#define H_PIN_4_PORT                                                     (GPIOB)
#define H_PIN_4_PIN                                              (DL_GPIO_PIN_2)
#define H_PIN_4_IOMUX                                            (IOMUX_PINCM15)
/* Defines for PIN_5: GPIOA.7 with pinCMx 14 on package pin 49 */
#define H_PIN_5_PORT                                                     (GPIOA)
#define H_PIN_5_PIN                                              (DL_GPIO_PIN_7)
#define H_PIN_5_IOMUX                                            (IOMUX_PINCM14)
/* Defines for PIN_6: GPIOB.1 with pinCMx 13 on package pin 48 */
#define H_PIN_6_PORT                                                     (GPIOB)
#define H_PIN_6_PIN                                              (DL_GPIO_PIN_1)
#define H_PIN_6_IOMUX                                            (IOMUX_PINCM13)
/* Defines for PIN_7: GPIOB.0 with pinCMx 12 on package pin 47 */
#define H_PIN_7_PORT                                                     (GPIOB)
#define H_PIN_7_PIN                                              (DL_GPIO_PIN_0)
#define H_PIN_7_IOMUX                                            (IOMUX_PINCM12)
/* Defines for PIN_8: GPIOA.6 with pinCMx 11 on package pin 46 */
#define H_PIN_8_PORT                                                     (GPIOA)
#define H_PIN_8_PIN                                              (DL_GPIO_PIN_6)
#define H_PIN_8_IOMUX                                            (IOMUX_PINCM11)
/* Defines for PIN_9: GPIOA.5 with pinCMx 10 on package pin 45 */
#define H_PIN_9_PORT                                                     (GPIOA)
#define H_PIN_9_PIN                                              (DL_GPIO_PIN_5)
#define H_PIN_9_IOMUX                                            (IOMUX_PINCM10)
/* Defines for PIN_10: GPIOA.4 with pinCMx 9 on package pin 44 */
#define H_PIN_10_PORT                                                    (GPIOA)
#define H_PIN_10_PIN                                             (DL_GPIO_PIN_4)
#define H_PIN_10_IOMUX                                            (IOMUX_PINCM9)
/* Defines for PIN_11: GPIOA.3 with pinCMx 8 on package pin 43 */
#define H_PIN_11_PORT                                                    (GPIOA)
#define H_PIN_11_PIN                                             (DL_GPIO_PIN_3)
#define H_PIN_11_IOMUX                                            (IOMUX_PINCM8)
/* Defines for PIN_12: GPIOA.2 with pinCMx 7 on package pin 42 */
#define H_PIN_12_PORT                                                    (GPIOA)
#define H_PIN_12_PIN                                             (DL_GPIO_PIN_2)
#define H_PIN_12_IOMUX                                            (IOMUX_PINCM7)
/* Defines for PIN_13: GPIOA.31 with pinCMx 6 on package pin 39 */
#define H_PIN_13_PORT                                                    (GPIOA)
#define H_PIN_13_PIN                                            (DL_GPIO_PIN_31)
#define H_PIN_13_IOMUX                                            (IOMUX_PINCM6)
/* Port definition for Pin Group GPIO_ENCODER */
#define GPIO_ENCODER_PORT                                                (GPIOB)

/* Defines for PIN_A1: GPIOB.17 with pinCMx 43 on package pin 14 */
// pins affected by this interrupt request:["PIN_A1","PIN_B1","PIN_A2","PIN_B2"]
#define GPIO_ENCODER_INT_IRQN                                   (GPIOB_INT_IRQn)
#define GPIO_ENCODER_INT_IIDX                   (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define GPIO_ENCODER_PIN_A1_IIDX                            (DL_GPIO_IIDX_DIO17)
#define GPIO_ENCODER_PIN_A1_PIN                                 (DL_GPIO_PIN_17)
#define GPIO_ENCODER_PIN_A1_IOMUX                                (IOMUX_PINCM43)
/* Defines for PIN_B1: GPIOB.16 with pinCMx 33 on package pin 4 */
#define GPIO_ENCODER_PIN_B1_IIDX                            (DL_GPIO_IIDX_DIO16)
#define GPIO_ENCODER_PIN_B1_PIN                                 (DL_GPIO_PIN_16)
#define GPIO_ENCODER_PIN_B1_IOMUX                                (IOMUX_PINCM33)
/* Defines for PIN_A2: GPIOB.14 with pinCMx 31 on package pin 2 */
#define GPIO_ENCODER_PIN_A2_IIDX                            (DL_GPIO_IIDX_DIO14)
#define GPIO_ENCODER_PIN_A2_PIN                                 (DL_GPIO_PIN_14)
#define GPIO_ENCODER_PIN_A2_IOMUX                                (IOMUX_PINCM31)
/* Defines for PIN_B2: GPIOB.13 with pinCMx 30 on package pin 1 */
#define GPIO_ENCODER_PIN_B2_IIDX                            (DL_GPIO_IIDX_DIO13)
#define GPIO_ENCODER_PIN_B2_PIN                                 (DL_GPIO_PIN_13)
#define GPIO_ENCODER_PIN_B2_IOMUX                                (IOMUX_PINCM30)



/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_0_init(void);
void SYSCFG_DL_TIMER_TICK_init(void);
void SYSCFG_DL_UART_0_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
