#include "ctx.h"

extern s16 D_80140372_bgmSeq;
extern s16 D_80140420_bgmFadeStep;

void Ski_FadeOutBGM_8011F490(s16 frames) {
    if (D_80140372_bgmSeq >= 0) {
        D_80140420_bgmFadeStep = -0x2000 / frames;
    }
}
