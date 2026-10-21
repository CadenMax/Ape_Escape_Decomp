#include "ctx.h"

extern s16 D_8013986C_seTable[];
extern s16 D_80140370_seBank;
extern s32 Snd_PlaySEEx_8013497C(s32, s32, s32, s32, s32, s32);

s16 Ski_PlaySE_8011F2E0(s16 idx) {
    s16 v;

    if ((u16)idx < 0x18) {
        v = D_8013986C_seTable[idx];
        if (v >= 0) {
            return Snd_PlaySEEx_8013497C(D_80140370_seBank, (s8)(v >> 8), v & 0xFF, 0x1000, 0x1000, 0x1000);
        }
    }

    return -1;
}
