/*
 * @Author: wujunpeng
 * @Date: 2026-02-07 22:09:14
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-05-09 16:04:41
 * @FilePath: \lvgl_digital_aux\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\display\display.c
 */

#include "type.h"
#include "app_config.h"
#include "timer.h"
#include "display.h"
#include "seg_panel.h"
//#include "seg_lcd_disp.h"
#include "seg_led_disp.h"
//#include "sled_disp.h"
#include "breakpoint.h"
#include "power_monitor.h"
#include "debug.h"
#include "app_message.h"
#include "media_play_api.h"
#include "main_task.h"
#include "audio_core_api.h"
#include "ctrlvars.h"
#include "radio_api.h"
#ifdef CFG_APP_RTC_MODE_EN
#include "rtc_mode.h"
#endif
#include "led.h"
#ifdef CFG_FUNC_DISPLAY_EN

void DispInit(bool IsStandBy)
{
	
}

// 主函数调用.
void Display(uint16_t msgRecv)
{
    Spectrum_GRAM_Fill();
    Spectrum_Draw();
    if (gMyVars.mySelLed)   //sel灯
    {
        SEL_LED_ON();
    }
    else
    {
        SEL_LED_OFF();
    }
}


#endif
