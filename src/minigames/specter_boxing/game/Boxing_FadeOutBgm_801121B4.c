#include "ctx.h"

extern s16 D_80135DC0_bgmSeq;
extern s16 D_80135DCA_bgmFadeStep;

void Boxing_FadeOutBgm_801121B4(s16 frames) {
    if (D_80135DC0_bgmSeq >= 0) {
        D_80135DCA_bgmFadeStep = -0x1C00 / frames;
    }
}
