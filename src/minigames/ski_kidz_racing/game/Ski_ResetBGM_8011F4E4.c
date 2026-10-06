#include "ctx.h"

extern s16 D_80140372_bgmSeq;
extern s16 D_80140376_bgmIndex;
extern s16 D_80140420_bgmFadeStep;
extern s16 D_80140430_bgmVolume;

void Ski_ResetBGM_8011F4E4(void) {
    D_80140372_bgmSeq = -1;
    D_80140376_bgmIndex = -1;
    D_80140420_bgmFadeStep = 0;
    D_80140430_bgmVolume = 0;
}
