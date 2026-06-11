/*
 * @Author: wujunpeng
 * @Date: 2026-02-07 22:09:14
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-02-27 11:50:05
 * @FilePath: \lvgl_digital_aux\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\display\display.h
 */
#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "type.h"
#include "timeout.h"

void DispInit(bool IsStandBy);

// 主函数调用.
void Display(uint16_t msgRecv);

#endif
