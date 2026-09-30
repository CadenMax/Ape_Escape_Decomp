#include "ctx.h"

extern u16 D_800BCEC0;
extern u16 D_800BCED4;
extern s16 D_800BCD5C[4];
extern s16 D_800BCD64[4];
extern u16 D_8013986C[];
extern s16 D_800BCE38;
extern void Snd_PlaySEEx_8013497C(s32, s32, s32, s32, s32, s32);

void Ski_PlayPlayerSE_8011E8FC(s16 idx, s16 arg1) {
    u16 v;
    s16 x;
    s16 y;

    if (!(D_800BCEC0 & 0x400) || !(D_800BCED4 & 2)) {
        if ((u16)arg1 < 0x18) {
            v = D_8013986C[arg1];
            if ((s16)v >= 0) {
                Snd_PlaySEEx_8013497C(D_800BCE38, (s16)v >> 8, v & 0xFF, 0x1000, 0x1000, 0x1000);
            }
        }
    } else {
        x = D_800BCD5C[idx];
        y = D_800BCD64[idx];
        if ((u16)arg1 < 0x18) {
            v = D_8013986C[arg1];
            if ((s16)v >= 0) {
                Snd_PlaySEEx_8013497C(D_800BCE38, (s16)v >> 8, v & 0xFF, x, y, 0x1000);
            }
        }
    }
}
