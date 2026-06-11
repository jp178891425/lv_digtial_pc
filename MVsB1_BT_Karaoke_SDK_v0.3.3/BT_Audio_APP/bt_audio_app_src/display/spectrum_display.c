/*
 * @Author: wujunpeng
 * @Date: 2026-02-27 11:00:45
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-02-27 23:17:13
 * @FilePath: \lvgl_digital_aux\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\display\spectrum_display.c
 */
/*
 * @Author: wujunpeng
 * @Date: 2025-10-23 17:00:55
 * @LastEditors: Do not edit
 * @LastEditTime: 2025-10-23 17:31:28
 * @FilePath: \shengka_yuan\MVsB1_BT_Karaoke_SDK_v0.3.3\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\display\spectrum_display.c
 */
#include "spectrum_display.h"
#include "type.h"
#include "ctrlvars.h"
#include "debug.h"
#include "my_i2c_driver.h"

SPECTRUM_DISPLAY_CONTEXT spectrumDisplayCt;

/*
 * 频谱等级阈值表（7个等级）
 * 等级0: 0        - 无音频
 * 等级1: 300      - -30dB
 * 等级2: 1000     - -20dB
 * 等级3: 3160     - -10dB
 * 等级4: 10000    - 0dB
 * 等级5: 16000    - +6dB
 * 等级6: 20000    - +10dB
 */
const uint32_t SpectrumLevelTab[22] = {
    0,      // 等级0: 不亮
    200,    //1
    400,    //2
    700,    //3
    1100,   //4
    1500,   //5
    1900,   //6 -30db
    2400,   //7
    3200,   //8
    4000,   //9
    5200,   //10
    6500,   //11 -10db
    7200,   //12
    8200,   //13
    9200,   //14
    11000,  //15 0dB
    12000,  //16
    13000,  //17
    14000,  //18 +6db
    17000,  //19
    21000,  //20
    23000,  //21 +10db
};

static uint8_t curLeftLevel = 0;
static uint8_t curRightLevel = 0;
/**
 * @brief 频谱等级计算和更新
 * @details 根据gCtrlVars.OutputAudioSdct_unit.level计算当前频谱等级(0-21)
 */
void Spectrum_GRAM_Fill()
{
    if (IsTimeOut(&spectrumDisplayCt.timer))
    {
        TimeOutSet(&spectrumDisplayCt.timer, 20);  // 20ms刷新一次
        
        //  +++++++++++++++++++++++左声道+++++++++++++++++++++++++
        // 计算当前音频电平对应的等级（0-21）
        for (curLeftLevel = 0; curLeftLevel < 22; curLeftLevel++)
        {   
            if (gCtrlVars.MusicLeftSdct_unit.level < SpectrumLevelTab[curLeftLevel])
            {
                // 找到第一个阈值大于当前电平的等级，使用前一个等级
                if (curLeftLevel > 0)
                {
                    curLeftLevel--;
                }
                break;
            }
        }
        
        // 防止超出范围
        if (curLeftLevel > 21)
        {
            curLeftLevel = 21;
        }
        
        // 等级平滑过渡（防止闪烁）
        int8_t leftDiff = curLeftLevel - spectrumDisplayCt.spectrumLeft;
        
        if (leftDiff > 0)
        {
            // 等级上升，快速响应
            spectrumDisplayCt.spectrumLeft = curLeftLevel;
        }
        else if (leftDiff < 0)
        {
            // 等级下降，缓慢下降（每次20ms下降1级）
            spectrumDisplayCt.spectrumLeft--;
        }

        //  +++++++++++++++++++++++右声道++++++++++++++++++++++++++
        for (curRightLevel = 0; curRightLevel < 22; curRightLevel++)
        {   
            if (gCtrlVars.MusicRightSdct_unit.level < SpectrumLevelTab[curRightLevel])
            {
                // 找到第一个阈值大于当前电平的等级，使用前一个等级
                if (curRightLevel > 0)
                {
                    curRightLevel--;
                }
                break;
            }
        }
        
        // 防止超出范围
        if (curRightLevel > 21)
        {
            curRightLevel = 21;
        }
        
        // 等级平滑过渡（防止闪烁）
        int8_t rightDiff = curRightLevel - spectrumDisplayCt.spectrumRight;
        
        if (rightDiff > 0)
        {
            // 等级上升，快速响应
            spectrumDisplayCt.spectrumRight = curRightLevel;
        }
        else if (rightDiff < 0)
        {
            // 等级下降，缓慢下降（每次20ms下降1级）
            spectrumDisplayCt.spectrumRight--;
        }
    }
}

/**
 * @brief 频谱LED显示更新
 * @details 根据当前等级控制LED点亮，等级向下覆盖
 * 
 * LED映射关系：
 * 等级1: LED31 + LED15
 * 等级2: LED32 + LED16
 * 等级3: LED33 + LED17
 * 等级4: LED28 + LED8
 * 等级5: LED29 + LED9 
 * 等级6: LED30 + LED10
 */
void Spectrum_Draw()
{    
    SendBuf[0] = spectrumDisplayCt.spectrumLeft; // 寄存器地址，假设为0x00
    SendBuf[1] = spectrumDisplayCt.spectrumRight; // 寄存器地址，假设为0x00
}