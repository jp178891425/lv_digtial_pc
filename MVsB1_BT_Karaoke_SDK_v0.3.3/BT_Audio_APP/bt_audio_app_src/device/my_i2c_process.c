/*
 * @Author: wujunpeng
 * @Date: 2026-03-02 11:11:25
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-03-02 15:42:52
 * @FilePath: \lvgl_digital_aux\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\device\my_i2c_process.c
 */
#include "ctrlvars.h"
const uint16_t gainTab[31] = {
    0x02D8,0x0331,0x0395,0x0404,0x0482,0x050F,0x05AA,0x065E,0x072D,0x07FD,0x08F7,0x0A18,0x0B44,0x0CD6,0x0E3B,
    0x1000,
    0x11FC,0x141D,0x169A,0x1945,0x1C60,0x1FF6,0x23AA,0x280B,0x29CC,0x2D02,0x3297,0x34BC,0x389C,0x3C8C,0x3FB2,
};

void MyI2CProcess(void)
{
    //GAIN
    if (gMyVars.myGainTemp != gMyVars.myGain)
    {
        gMyVars.myGain = gMyVars.myGainTemp;
        gCtrlVars.aux_gain_control_unit.gain = gainTab[gMyVars.myGain];
    }
    //PHANTOM
    if (gMyVars.myPhantomTemp != gMyVars.myPhantom)
    {
        gMyVars.myPhantom = gMyVars.myPhantomTemp;
        //待定：按键输出高电平
    }
    //FXVOL
    if (gMyVars.myFxVolTemp != gMyVars.myFxVol)
    {
        gMyVars.myFxVol = gMyVars.myFxVolTemp;
        //待定：
    }
    //MICFBE
    if (gMyVars.myMicFbeTemp != gMyVars.myMicFbe)
    {
        gMyVars.myMicFbe = gMyVars.myMicFbeTemp;
        //待定：按键输出高电平
    }
    //BASS
    if (gMyVars.myBassTemp != gMyVars.myBass)
    {
        gMyVars.myBass = gMyVars.myBassTemp;
        MusicEqGainSet(gMyVars.myBass, gMyVars.myMid, gMyVars.myTreble);
    }
    //MID
    if (gMyVars.myMidTemp != gMyVars.myMid)
    {
        gMyVars.myMid = gMyVars.myMidTemp;
        MusicEqGainSet(gMyVars.myBass, gMyVars.myMid, gMyVars.myTreble);
    }
    //TREBLE
    if (gMyVars.myTrebleTemp != gMyVars.myTreble)    
    {
        gMyVars.myTreble = gMyVars.myTrebleTemp;
        MusicEqGainSet(gMyVars.myBass, gMyVars.myMid, gMyVars.myTreble);
    }
    //MICHPF
    if (gMyVars.myMicHpfTemp != gMyVars.myMicHpf)
    {
        gMyVars.myMicHpf = gMyVars.myMicHpfTemp;
        MicEqFreqSet(gMyVars.myMicHpf);
    }
    //PAN
    if (gMyVars.myPanTemp != gMyVars.myPan)
    {
        gMyVars.myPan = gMyVars.myPanTemp;
        //待定：删除DAC某声道数据?
    }
}