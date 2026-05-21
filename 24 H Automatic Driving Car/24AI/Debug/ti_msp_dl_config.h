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



#define CPUCLK_FREQ                                                     80000000



/* Defines for PWM_MOTOR */
#define PWM_MOTOR_INST                                                     TIMA0
#define PWM_MOTOR_INST_IRQHandler                               TIMA0_IRQHandler
#define PWM_MOTOR_INST_INT_IRQN                                 (TIMA0_INT_IRQn)
#define PWM_MOTOR_INST_CLK_FREQ                                         10000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_MOTOR_C0_PORT                                             GPIOA
#define GPIO_PWM_MOTOR_C0_PIN                                      DL_GPIO_PIN_8
#define GPIO_PWM_MOTOR_C0_IOMUX                                  (IOMUX_PINCM19)
#define GPIO_PWM_MOTOR_C0_IOMUX_FUNC                 IOMUX_PINCM19_PF_TIMA0_CCP0
#define GPIO_PWM_MOTOR_C0_IDX                                DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_MOTOR_C1_PORT                                             GPIOA
#define GPIO_PWM_MOTOR_C1_PIN                                      DL_GPIO_PIN_9
#define GPIO_PWM_MOTOR_C1_IOMUX                                  (IOMUX_PINCM20)
#define GPIO_PWM_MOTOR_C1_IOMUX_FUNC                 IOMUX_PINCM20_PF_TIMA0_CCP1
#define GPIO_PWM_MOTOR_C1_IDX                                DL_TIMER_CC_1_INDEX



/* Defines for TIMER_0 */
#define TIMER_0_INST                                                     (TIMA1)
#define TIMER_0_INST_IRQHandler                                 TIMA1_IRQHandler
#define TIMER_0_INST_INT_IRQN                                   (TIMA1_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                         (49999U)
/* Defines for TIMER_1 */
#define TIMER_1_INST                                                     (TIMG0)
#define TIMER_1_INST_IRQHandler                                 TIMG0_IRQHandler
#define TIMER_1_INST_INT_IRQN                                   (TIMG0_INT_IRQn)
#define TIMER_1_INST_LOAD_VALUE                                          (4999U)




/* Defines for I2C_OLED */
#define I2C_OLED_INST                                                       I2C1
#define I2C_OLED_INST_IRQHandler                                 I2C1_IRQHandler
#define I2C_OLED_INST_INT_IRQN                                     I2C1_INT_IRQn
#define I2C_OLED_BUS_SPEED_HZ                                             100000
#define GPIO_I2C_OLED_SDA_PORT                                             GPIOA
#define GPIO_I2C_OLED_SDA_PIN                                     DL_GPIO_PIN_16
#define GPIO_I2C_OLED_IOMUX_SDA                                  (IOMUX_PINCM38)
#define GPIO_I2C_OLED_IOMUX_SDA_FUNC                   IOMUX_PINCM38_PF_I2C1_SDA
#define GPIO_I2C_OLED_SCL_PORT                                             GPIOA
#define GPIO_I2C_OLED_SCL_PIN                                     DL_GPIO_PIN_17
#define GPIO_I2C_OLED_IOMUX_SCL                                  (IOMUX_PINCM39)
#define GPIO_I2C_OLED_IOMUX_SCL_FUNC                   IOMUX_PINCM39_PF_I2C1_SCL


/* Defines for UART_0 */
#define UART_0_INST                                                        UART1
#define UART_0_INST_IRQHandler                                  UART1_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART1_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOB
#define GPIO_UART_0_TX_PORT                                                GPIOB
#define GPIO_UART_0_RX_PIN                                         DL_GPIO_PIN_7
#define GPIO_UART_0_TX_PIN                                         DL_GPIO_PIN_6
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM24)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM23)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM24_PF_UART1_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM23_PF_UART1_TX
#define UART_0_BAUD_RATE                                                (115200)
#define UART_0_IBRD_40_MHZ_115200_BAUD                                      (21)
#define UART_0_FBRD_40_MHZ_115200_BAUD                                      (45)
/* Defines for UART_DEBUG */
#define UART_DEBUG_INST                                                    UART0
#define UART_DEBUG_INST_IRQHandler                              UART0_IRQHandler
#define UART_DEBUG_INST_INT_IRQN                                  UART0_INT_IRQn
#define GPIO_UART_DEBUG_RX_PORT                                            GPIOA
#define GPIO_UART_DEBUG_TX_PORT                                            GPIOA
#define GPIO_UART_DEBUG_RX_PIN                                    DL_GPIO_PIN_11
#define GPIO_UART_DEBUG_TX_PIN                                    DL_GPIO_PIN_10
#define GPIO_UART_DEBUG_IOMUX_RX                                 (IOMUX_PINCM22)
#define GPIO_UART_DEBUG_IOMUX_TX                                 (IOMUX_PINCM21)
#define GPIO_UART_DEBUG_IOMUX_RX_FUNC                  IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_DEBUG_IOMUX_TX_FUNC                  IOMUX_PINCM21_PF_UART0_TX
#define UART_DEBUG_BAUD_RATE                                              (9600)
#define UART_DEBUG_IBRD_40_MHZ_9600_BAUD                                   (260)
#define UART_DEBUG_FBRD_40_MHZ_9600_BAUD                                    (27)





/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for LED1: GPIOB.9 with pinCMx 26 on package pin 61 */
#define LED_LED1_PIN                                             (DL_GPIO_PIN_9)
#define LED_LED1_IOMUX                                           (IOMUX_PINCM26)
/* Port definition for Pin Group BEEP */
#define BEEP_PORT                                                        (GPIOB)

/* Defines for PIN_0: GPIOB.8 with pinCMx 25 on package pin 60 */
#define BEEP_PIN_0_PIN                                           (DL_GPIO_PIN_8)
#define BEEP_PIN_0_IOMUX                                         (IOMUX_PINCM25)
/* Port definition for Pin Group GPIO_MOTOR */
#define GPIO_MOTOR_PORT                                                  (GPIOA)

/* Defines for AIN1: GPIOA.12 with pinCMx 34 on package pin 5 */
#define GPIO_MOTOR_AIN1_PIN                                     (DL_GPIO_PIN_12)
#define GPIO_MOTOR_AIN1_IOMUX                                    (IOMUX_PINCM34)
/* Defines for AIN2: GPIOA.13 with pinCMx 35 on package pin 6 */
#define GPIO_MOTOR_AIN2_PIN                                     (DL_GPIO_PIN_13)
#define GPIO_MOTOR_AIN2_IOMUX                                    (IOMUX_PINCM35)
/* Defines for BIN1: GPIOA.14 with pinCMx 36 on package pin 7 */
#define GPIO_MOTOR_BIN1_PIN                                     (DL_GPIO_PIN_14)
#define GPIO_MOTOR_BIN1_IOMUX                                    (IOMUX_PINCM36)
/* Defines for BIN2: GPIOA.15 with pinCMx 37 on package pin 8 */
#define GPIO_MOTOR_BIN2_PIN                                     (DL_GPIO_PIN_15)
#define GPIO_MOTOR_BIN2_IOMUX                                    (IOMUX_PINCM37)
/* Port definition for Pin Group KEY */
#define KEY_PORT                                                         (GPIOA)

/* Defines for KEY1: GPIOA.2 with pinCMx 7 on package pin 42 */
#define KEY_KEY1_PIN                                             (DL_GPIO_PIN_2)
#define KEY_KEY1_IOMUX                                            (IOMUX_PINCM7)
/* Defines for KEY2: GPIOA.7 with pinCMx 14 on package pin 49 */
#define KEY_KEY2_PIN                                             (DL_GPIO_PIN_7)
#define KEY_KEY2_IOMUX                                           (IOMUX_PINCM14)
/* Port definition for Pin Group Encoder */
#define Encoder_PORT                                                     (GPIOB)

/* Defines for A: GPIOB.19 with pinCMx 45 on package pin 16 */
// pins affected by this interrupt request:["A","B","C","D"]
#define Encoder_INT_IRQN                                        (GPIOB_INT_IRQn)
#define Encoder_INT_IIDX                        (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define Encoder_A_IIDX                                      (DL_GPIO_IIDX_DIO19)
#define Encoder_A_PIN                                           (DL_GPIO_PIN_19)
#define Encoder_A_IOMUX                                          (IOMUX_PINCM45)
/* Defines for B: GPIOB.18 with pinCMx 44 on package pin 15 */
#define Encoder_B_IIDX                                      (DL_GPIO_IIDX_DIO18)
#define Encoder_B_PIN                                           (DL_GPIO_PIN_18)
#define Encoder_B_IOMUX                                          (IOMUX_PINCM44)
/* Defines for C: GPIOB.24 with pinCMx 52 on package pin 23 */
#define Encoder_C_IIDX                                      (DL_GPIO_IIDX_DIO24)
#define Encoder_C_PIN                                           (DL_GPIO_PIN_24)
#define Encoder_C_IOMUX                                          (IOMUX_PINCM52)
/* Defines for D: GPIOB.20 with pinCMx 48 on package pin 19 */
#define Encoder_D_IIDX                                      (DL_GPIO_IIDX_DIO20)
#define Encoder_D_PIN                                           (DL_GPIO_PIN_20)
#define Encoder_D_IOMUX                                          (IOMUX_PINCM48)
/* Defines for Sensor1: GPIOA.18 with pinCMx 40 on package pin 11 */
#define Gray_Sensor1_PORT                                                (GPIOA)
#define Gray_Sensor1_PIN                                        (DL_GPIO_PIN_18)
#define Gray_Sensor1_IOMUX                                       (IOMUX_PINCM40)
/* Defines for Sensor2: GPIOA.21 with pinCMx 46 on package pin 17 */
#define Gray_Sensor2_PORT                                                (GPIOA)
#define Gray_Sensor2_PIN                                        (DL_GPIO_PIN_21)
#define Gray_Sensor2_IOMUX                                       (IOMUX_PINCM46)
/* Defines for Sensor3: GPIOA.22 with pinCMx 47 on package pin 18 */
#define Gray_Sensor3_PORT                                                (GPIOA)
#define Gray_Sensor3_PIN                                        (DL_GPIO_PIN_22)
#define Gray_Sensor3_IOMUX                                       (IOMUX_PINCM47)
/* Defines for Sensor4: GPIOA.23 with pinCMx 53 on package pin 24 */
#define Gray_Sensor4_PORT                                                (GPIOA)
#define Gray_Sensor4_PIN                                        (DL_GPIO_PIN_23)
#define Gray_Sensor4_IOMUX                                       (IOMUX_PINCM53)
/* Defines for Sensor5: GPIOA.24 with pinCMx 54 on package pin 25 */
#define Gray_Sensor5_PORT                                                (GPIOA)
#define Gray_Sensor5_PIN                                        (DL_GPIO_PIN_24)
#define Gray_Sensor5_IOMUX                                       (IOMUX_PINCM54)
/* Defines for Sensor6: GPIOA.25 with pinCMx 55 on package pin 26 */
#define Gray_Sensor6_PORT                                                (GPIOA)
#define Gray_Sensor6_PIN                                        (DL_GPIO_PIN_25)
#define Gray_Sensor6_IOMUX                                       (IOMUX_PINCM55)
/* Defines for Sensor7: GPIOA.26 with pinCMx 59 on package pin 30 */
#define Gray_Sensor7_PORT                                                (GPIOA)
#define Gray_Sensor7_PIN                                        (DL_GPIO_PIN_26)
#define Gray_Sensor7_IOMUX                                       (IOMUX_PINCM59)
/* Defines for Sensor8: GPIOA.27 with pinCMx 60 on package pin 31 */
#define Gray_Sensor8_PORT                                                (GPIOA)
#define Gray_Sensor8_PIN                                        (DL_GPIO_PIN_27)
#define Gray_Sensor8_IOMUX                                       (IOMUX_PINCM60)
/* Defines for Sensor9: GPIOA.28 with pinCMx 3 on package pin 35 */
#define Gray_Sensor9_PORT                                                (GPIOA)
#define Gray_Sensor9_PIN                                        (DL_GPIO_PIN_28)
#define Gray_Sensor9_IOMUX                                        (IOMUX_PINCM3)
/* Defines for Sensor10: GPIOA.31 with pinCMx 6 on package pin 39 */
#define Gray_Sensor10_PORT                                               (GPIOA)
#define Gray_Sensor10_PIN                                       (DL_GPIO_PIN_31)
#define Gray_Sensor10_IOMUX                                       (IOMUX_PINCM6)
/* Defines for Sensor11: GPIOB.2 with pinCMx 15 on package pin 50 */
#define Gray_Sensor11_PORT                                               (GPIOB)
#define Gray_Sensor11_PIN                                        (DL_GPIO_PIN_2)
#define Gray_Sensor11_IOMUX                                      (IOMUX_PINCM15)
/* Defines for Sensor12: GPIOB.3 with pinCMx 16 on package pin 51 */
#define Gray_Sensor12_PORT                                               (GPIOB)
#define Gray_Sensor12_PIN                                        (DL_GPIO_PIN_3)
#define Gray_Sensor12_IOMUX                                      (IOMUX_PINCM16)

/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_MOTOR_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_TIMER_1_init(void);
void SYSCFG_DL_I2C_OLED_init(void);
void SYSCFG_DL_UART_0_init(void);
void SYSCFG_DL_UART_DEBUG_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
