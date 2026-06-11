/*
 * @Author: wujunpeng
 * @Date: 2026-02-08 17:27:55
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-05-08 11:50:29
 * @FilePath: \lvgl_digital_aux\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\display\led.h
 */
#ifndef _LED_H_
#define _LED_H_

#include "gpio.h"
#include "timeout.h"
#include "sys_gpio.h"
#define MUTE_CTL_PORT             B
#define MUTE_CTL_PIN              GPIO_INDEX0
#define MUTE_GPIO_PORT            GPIOB0

#define MUTE_CTL_IE               STRING_CONNECT(GPIO,MUTE_CTL_PORT,GPIE)
#define MUTE_CTL_OE               STRING_CONNECT(GPIO,MUTE_CTL_PORT,GPOE)
#define MUTE_CTL_PU               STRING_CONNECT(GPIO,MUTE_CTL_PORT,GPPU)
#define MUTE_CTL_PD               STRING_CONNECT(GPIO,MUTE_CTL_PORT,GPPD)
#define MUTE_CTL_IN               STRING_CONNECT(GPIO,MUTE_CTL_PORT,GPIN)
#define MUTE_CTL_OUT              STRING_CONNECT(GPIO,MUTE_CTL_PORT,GPOUT)

#define PAL_CTL_PORT             B
#define PAL_CTL_PIN              GPIO_INDEX1
#define PAL_GPIO_PORT            GPIOB1

#define PAL_CTL_IE               STRING_CONNECT(GPIO,PAL_CTL_PORT,GPIE)
#define PAL_CTL_OE               STRING_CONNECT(GPIO,PAL_CTL_PORT,GPOE)
#define PAL_CTL_PU               STRING_CONNECT(GPIO,PAL_CTL_PORT,GPPU)
#define PAL_CTL_PD               STRING_CONNECT(GPIO,PAL_CTL_PORT,GPPD)
#define PAL_CTL_IN               STRING_CONNECT(GPIO,PAL_CTL_PORT,GPIN)
#define PAL_CTL_OUT              STRING_CONNECT(GPIO,PAL_CTL_PORT,GPOUT)

#define SEL_CTL_PORT             A
#define SEL_CTL_PIN              GPIO_INDEX10
#define SEL_GPIO_PORT            GPIOA10

#define SEL_CTL_IE               STRING_CONNECT(GPIO,SEL_CTL_PORT,GPIE)
#define SEL_CTL_OE               STRING_CONNECT(GPIO,SEL_CTL_PORT,GPOE)
#define SEL_CTL_PU               STRING_CONNECT(GPIO,SEL_CTL_PORT,GPPU)
#define SEL_CTL_PD               STRING_CONNECT(GPIO,SEL_CTL_PORT,GPPD)
#define SEL_CTL_IN               STRING_CONNECT(GPIO,SEL_CTL_PORT,GPIN)
#define SEL_CTL_OUT              STRING_CONNECT(GPIO,SEL_CTL_PORT,GPOUT)

#define MUTE_LED_ON()      do{\
						 GPIO_RegOneBitClear(MUTE_CTL_IE, MUTE_CTL_PIN);\
						 GPIO_RegOneBitSet(MUTE_CTL_OE,   MUTE_CTL_PIN);\
						 GPIO_RegOneBitSet(MUTE_CTL_OUT,  MUTE_CTL_PIN);\
                        }while(0);

#define MUTE_LED_OFF()     do{\
						 GPIO_RegOneBitClear(MUTE_CTL_IE,  MUTE_CTL_PIN);\
						 GPIO_RegOneBitSet(MUTE_CTL_OE,    MUTE_CTL_PIN);\
						 GPIO_RegOneBitClear(MUTE_CTL_OUT, MUTE_CTL_PIN);\
                        }while(0);

#define PAL_LED_ON()      do{\
						 GPIO_RegOneBitClear(PAL_CTL_IE, PAL_CTL_PIN);\
						 GPIO_RegOneBitSet(PAL_CTL_OE,   PAL_CTL_PIN);\
						 GPIO_RegOneBitSet(PAL_CTL_OUT,  PAL_CTL_PIN);\
                        }while(0);

#define PAL_LED_OFF()     do{\
						 GPIO_RegOneBitClear(PAL_CTL_IE,  PAL_CTL_PIN);\
						 GPIO_RegOneBitSet(PAL_CTL_OE,    PAL_CTL_PIN);\
						 GPIO_RegOneBitClear(PAL_CTL_OUT, PAL_CTL_PIN);\
                        }while(0);

#define SEL_LED_ON()      do{\
						 GPIO_RegOneBitClear(SEL_CTL_IE, SEL_CTL_PIN);\
						 GPIO_RegOneBitSet(SEL_CTL_OE,   SEL_CTL_PIN);\
						 GPIO_RegOneBitSet(SEL_CTL_OUT,  SEL_CTL_PIN);\
                        }while(0);

#define SEL_LED_OFF()     do{\
						 GPIO_RegOneBitClear(SEL_CTL_IE,  SEL_CTL_PIN);\
						 GPIO_RegOneBitSet(SEL_CTL_OE,    SEL_CTL_PIN);\
						 GPIO_RegOneBitClear(SEL_CTL_OUT, SEL_CTL_PIN);\
                        }while(0);

void Led_init();
#endif