#include "ctx.h"

extern s16 D_80140420_bgmFadeStep;
extern s16 D_80140372_bgmSeq;
extern u16 D_80140430_bgmVolume;
extern s16 Snd_SetSeqVolume_80133C00(s16 seq, s16 vol);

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
