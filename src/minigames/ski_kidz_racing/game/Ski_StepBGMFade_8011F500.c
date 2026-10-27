// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80140430_bgmVolume
#include "ctx.h"
#include "ski.h"

// Declared as `u16 D_80140430_bgmVolume` (ski.h declares `s16 D_80140430_bgmVolume`): the shipped code in this file
// needs it.
extern u16 D_80140430_bgmVolume;

void Ski_StepBGMFade_8011F500(void) {
    u16 old;

    if (D_80140420_bgmFadeStep != 0) {
        if (D_80140372_bgmSeq >= 0) {
            old = D_80140430_bgmVolume;
            D_80140430_bgmVolume = old + D_80140420_bgmFadeStep;
            if ((s16)D_80140430_bgmVolume < 0) {
                D_80140420_bgmFadeStep = 0;
                D_80140430_bgmVolume = 0;
            }

            if ((s16)D_80140430_bgmVolume >= 0x2000) {
                D_80140430_bgmVolume = 0x1FFF;
                D_80140420_bgmFadeStep = 0;
            }

            if ((old ^ D_80140430_bgmVolume) & 0xFF80) {
                Snd_SetSeqVolume_80133C00(D_80140372_bgmSeq, (s16)D_80140430_bgmVolume >> 7);
            }
        }
    }
}
