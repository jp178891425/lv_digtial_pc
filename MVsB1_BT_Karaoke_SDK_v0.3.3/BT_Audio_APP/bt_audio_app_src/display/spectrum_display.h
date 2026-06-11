#ifndef _SPECTRUM_DISPLAY_H_
#define _SPECTRUM_DISPLAY_H_
#include "timeout.h"
typedef struct _SPECTRUM_DISPLAY_CONTEXT_
{
    TIMER timer;
    uint8_t spectrumLeft;
    uint8_t spectrumRight;
}SPECTRUM_DISPLAY_CONTEXT;
extern SPECTRUM_DISPLAY_CONTEXT spectrumDisplayCt;

void Spectrum_GRAM_Fill();
void Spectrum_Draw();
#endif