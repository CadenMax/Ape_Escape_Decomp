#include "ctx.h"

extern s16 D_800BCEE8_bgmFadeStep;
extern s16 D_800BCE3A_bgmSeq;
extern u16 D_800BCEF8_bgmVolume;
extern void Snd_SetSeqVolume_80133C00(s32, s32);

void Ski_StepBGMFade_8011F500(void) {
    u16 old;

    if (D_800BCEE8_bgmFadeStep != 0) {
        if (D_800BCE3A_bgmSeq >= 0) {
            old = D_800BCEF8_bgmVolume;
            D_800BCEF8_bgmVolume = old + D_800BCEE8_bgmFadeStep;
            if ((s16)D_800BCEF8_bgmVolume < 0) {
                D_800BCEE8_bgmFadeStep = 0;
                D_800BCEF8_bgmVolume = 0;
            }
            if ((s16)D_800BCEF8_bgmVolume >= 0x2000) {
                D_800BCEF8_bgmVolume = 0x1FFF;
                D_800BCEE8_bgmFadeStep = 0;
            }
            if ((old ^ D_800BCEF8_bgmVolume) & 0xFF80) {
                Snd_SetSeqVolume_80133C00(D_800BCE3A_bgmSeq, (s16)D_800BCEF8_bgmVolume >> 7);
            }
        }
    }
}
