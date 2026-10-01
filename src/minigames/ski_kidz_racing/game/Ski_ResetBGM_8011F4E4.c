#include "ctx.h"

extern s16 D_800BCE3A_bgmSeq;
extern s16 D_800BCE3E_bgmIndex;
extern s16 D_800BCEE8_bgmFadeStep;
extern s16 D_800BCEF8_bgmVolume;

void Ski_ResetBGM_8011F4E4(void) {
    D_800BCE3A_bgmSeq = -1;
    D_800BCE3E_bgmIndex = -1;
    D_800BCEE8_bgmFadeStep = 0;
    D_800BCEF8_bgmVolume = 0;
}
