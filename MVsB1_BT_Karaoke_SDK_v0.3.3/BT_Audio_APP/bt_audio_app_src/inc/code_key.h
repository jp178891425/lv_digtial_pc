/*
 * @Author: wujunpeng
 * @Date: 2025-11-17 15:43:25
 * @LastEditors: Do not edit
 * @LastEditTime: 2025-11-27 22:16:36
 * @FilePath: \lvgl_digtial_v01\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\inc\code_key.h
 */
/**
 **************************************************************************************
 * @file    code_key.h
 * @brief   code key 
 *
 * @author  pi
 * @version V1.0.0
 *
 * $Created: 2018-1-17 16:40:00$
 *
 * @Copyright (C) 2018, Shanghai Mountain View Silicon Co.,Ltd. All rights reserved.
 **************************************************************************************
 */


#ifndef __CODE_KEY_H__
#define __CODE_KEY_H__

#ifdef  __cplusplus
extern "C" {
#endif//__cplusplus

#include <type.h>

typedef enum _CodeKeyType
{
    CODE_KEY_NONE = 0,
    CODE_KEY_BACKWARD,
    CODE_KEY_FORWARD,
}CodeKeyType;

// Initialize coding key scan (GPIO) operation.
// Config interrupt at negative edge of signal-A
void CodeKeyInit(void);

// Key process, image key value to key event.
CodeKeyType CodeKeyScan(void);

//[XH]
void CodeKeyCheckInTimer(void);
#ifdef  __cplusplus
}
#endif//__cplusplus

#endif//__CODE_KEY_H__
