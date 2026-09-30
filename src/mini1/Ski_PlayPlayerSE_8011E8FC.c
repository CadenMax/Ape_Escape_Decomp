#include "ctx.h"

extern u16 D_800BCEC0_raceFlags;
extern u16 D_800BCED4_options;
extern s16 D_800BCD5C_playerSEVolL[4];
extern s16 D_800BCD64_playerSEVolR[4];
extern u16 D_8013986C_seTable[];
extern s16 D_800BCE38_seBank;
extern void Snd_PlaySEEx_8013497C(s32, s32, s32, s32, s32, s32);

void Ski_PlayPlayerSE_8011E8FC(s16 idx, s16 arg1) {
    u16 v;
    s16 x;
    s16 y;

    if (!(D_800BCEC0_raceFlags & 0x400) || !(D_800BCED4_options & 2)) {
        if ((u16)arg1 < 0x18) {
            v = D_8013986C_seTable[arg1];
            if ((s16)v >= 0) {
                Snd_PlaySEEx_8013497C(D_800BCE38_seBank, (s16)v >> 8, v & 0xFF, 0x1000, 0x1000, 0x1000);
            }
        }
    } else {
        x = D_800BCD5C_playerSEVolL[idx];
        y = D_800BCD64_playerSEVolR[idx];
        if ((u16)arg1 < 0x18) {
            v = D_8013986C_seTable[arg1];
            if ((s16)v >= 0) {
                Snd_PlaySEEx_8013497C(D_800BCE38_seBank, (s16)v >> 8, v & 0xFF, x, y, 0x1000);
            }
        }
    }
}
