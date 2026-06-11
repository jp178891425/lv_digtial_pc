/*
 * @Author: wujunpeng
 * @Date: 2026-02-08 17:27:49
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-05-11 16:52:33
 * @FilePath: \lvgl_digital_aux\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\display\led.c
 */
#include "led.h"

void Led_init(){
    GPIO_PortBModeSet(MUTE_GPIO_PORT, 0); //[WJP]要根据PORTA,PORTB修改函数
    //输入相关
    GPIO_RegOneBitClear(MUTE_CTL_IE,MUTE_CTL_PIN);
    GPIO_RegOneBitClear(MUTE_CTL_PU,MUTE_CTL_PIN);
    GPIO_RegOneBitClear(MUTE_CTL_PD,MUTE_CTL_PIN);
    GPIO_PortBPulldownSet(MUTE_CTL_PIN, 0);//[WJP]要根据PORTA,PORTB修改函数
    //输出相关
    GPIO_RegOneBitSet(MUTE_CTL_OE,MUTE_CTL_PIN);
    GPIO_RegOneBitClear(MUTE_CTL_OUT,MUTE_CTL_PIN);
    GPIO_PortBOutDsSet(MUTE_CTL_PIN,GPIO_PortB_OUTDS_8MA);//[WJP]要根据PORTA,PORTB修改函数


    GPIO_PortBModeSet(PAL_GPIO_PORT, 0); //[WJP]要根据PORTA,PORTB修改函数
    //输入相关
    GPIO_RegOneBitClear(PAL_CTL_IE,PAL_CTL_PIN);
    GPIO_RegOneBitClear(PAL_CTL_PU,PAL_CTL_PIN);
    GPIO_RegOneBitClear(PAL_CTL_PD,PAL_CTL_PIN);
    GPIO_PortBPulldownSet(PAL_CTL_PIN, 0);//[WJP]要根据PORTA,PORTB修改函数
    //输出相关
    GPIO_RegOneBitSet(PAL_CTL_OE,PAL_CTL_PIN);
    GPIO_RegOneBitClear(PAL_CTL_OUT,PAL_CTL_PIN);
    GPIO_PortBOutDsSet(PAL_CTL_PIN,GPIO_PortB_OUTDS_8MA);//[WJP]要根据PORTA,PORTB修改函数

    GPIO_PortAModeSet(SEL_GPIO_PORT, 0); //[WJP]要根据PORTA,PORTB修改函数
    //输入相关
    GPIO_RegOneBitClear(SEL_CTL_IE,SEL_CTL_PIN);
    GPIO_RegOneBitClear(SEL_CTL_PU,SEL_CTL_PIN);
    GPIO_RegOneBitClear(SEL_CTL_PD,SEL_CTL_PIN);
    GPIO_PortAPulldownSet(SEL_CTL_PIN, 0);//[WJP]要根据PORTA,PORTB修改函数
    //输出相关
    GPIO_RegOneBitSet(SEL_CTL_OE,SEL_CTL_PIN);
    GPIO_RegOneBitClear(SEL_CTL_OUT,SEL_CTL_PIN);
    GPIO_PortAOutDsSet(SEL_CTL_PIN,GPIO_PortA_OUTDS_8MA);//[WJP]要根据PORTA,PORTB修改函数
    // TimeOutSet(&bt_led_ct.bt_led_timer,0);//直接超时
    // bt_led_ct.bt_led_timer.IsTimeOut = 1;
}