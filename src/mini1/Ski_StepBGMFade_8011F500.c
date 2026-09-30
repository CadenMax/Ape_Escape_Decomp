#include "ctx.h"

extern s16 D_800BCEE8;
extern s16 D_800BCE3A;
extern u16 D_800BCEF8;
extern void Snd_SetSeqVolume_80133C00(s32, s32);

void Ski_StepBGMFade_8011F500(void) {
    u16 old;

    if (D_800BCEE8 != 0) {
        if (D_800BCE3A >= 0) {
            old = D_800BCEF8;
            D_800BCEF8 = old + D_800BCEE8;
            if ((s16)D_800BCEF8 < 0) {
                D_800BCEE8 = 0;
                D_800BCEF8 = 0;
            }
            if ((s16)D_800BCEF8 >= 0x2000) {
                D_800BCEF8 = 0x1FFF;
                D_800BCEE8 = 0;
            }
            if ((old ^ D_800BCEF8) & 0xFF80) {
                Snd_SetSeqVolume_80133C00(D_800BCE3A, (s16)D_800BCEF8 >> 7);
            }
        }
    }
}
