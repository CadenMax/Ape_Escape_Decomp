#include "ctx.h"

extern u16 D_8013986C[];
extern s16 D_800BCE38;
extern u16 D_800BCED4;
extern s32 Snd_PlaySEEx_8013497C(s32, s32, s32, s32, s32, s32);

s16 Ski_PlaySEPan_8011F358(s16 idx, s16 x, s16 y, s16 z) {
    u16 v;
    s16 sv;
    s32 m;

    if ((u16)idx >= 0x18 || (sv = v = D_8013986C[idx]) < 0) {
        return -1;
    }
    if (!(D_800BCED4 & 2)) {
        m = (x + y) >> 1;
        y = m;
        x = m;
    }
    return Snd_PlaySEEx_8013497C(D_800BCE38, sv >> 8, v & 0xFF, x, y, z);
}
