#include "ctx.h"

extern s16 D_800BCEBC_bgmSeq;
extern s16 D_800BCEC6_bgmFadeStep;

void Boxing_FadeOutBgm_801121B4(s16 frames) {
    if (D_800BCEBC_bgmSeq >= 0) {
        D_800BCEC6_bgmFadeStep = -0x1C00 / frames;
    }
}
