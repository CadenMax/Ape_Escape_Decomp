#include "ctx.h"

extern s16 D_800BCEBC_bgmSeq;
extern s16 D_800BCEBE_bgmIndex;
extern s16 D_800BCEC6_bgmFadeStep;
extern s16 D_800BCEC8_bgmVolume;

void Boxing_ResetBgm_80112208(void) {
    D_800BCEBC_bgmSeq = -1;
    D_800BCEBE_bgmIndex = -1;
    D_800BCEC6_bgmFadeStep = 0;
    D_800BCEC8_bgmVolume = 0;
}
