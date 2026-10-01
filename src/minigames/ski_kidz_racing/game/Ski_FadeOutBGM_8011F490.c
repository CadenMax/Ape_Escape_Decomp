#include "ctx.h"

extern s16 D_800BCE3A_bgmSeq;
extern s16 D_800BCEE8_bgmFadeStep;

void Ski_FadeOutBGM_8011F490(s16 frames) {
    if (D_800BCE3A_bgmSeq >= 0) {
        D_800BCEE8_bgmFadeStep = -0x2000 / frames;
    }
}
