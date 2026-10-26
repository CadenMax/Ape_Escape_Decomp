#include "ctx.h"
#include "ski.h"

extern u16 D_801403F8_raceFlags;
extern u16 D_8014040C_options;
extern s16 D_80140294_playerSEVolL[4];
extern s16 D_8014029C_playerSEVolR[4];
extern u16 D_8013986C_seTable[];
extern s16 D_80140370_seBank;

void Ski_PlayPlayerSE_8011E8FC(s16 idx, s16 se) {
    u16 v;
    s16 x;
    s16 y;

    if (!(D_801403F8_raceFlags & 0x400) || !(D_8014040C_options & 2)) {
        if ((u16)se < 0x18) {
            v = D_8013986C_seTable[se];
            if ((s16)v >= 0) {
                // Called through a cast where the bytes need it: it passes s32 where the function takes u8; it passes s32 where the function takes s16.
                ((s16 (*)(s32, s32, s32, s32, s32, s32))Snd_PlaySEEx_8013497C)(D_80140370_seBank, (s16)v >> 8, v & 0xFF, 0x1000, 0x1000, 0x1000);
            }
        }
    } else {
        x = D_80140294_playerSEVolL[idx];
        y = D_8014029C_playerSEVolR[idx];

        if ((u16)se < 0x18) {
            v = D_8013986C_seTable[se];
            if ((s16)v >= 0) {
                // Called through a cast where the bytes need it: it passes s32 where the function takes u8; it passes s32 where the function takes s16.
                ((s16 (*)(s32, s32, s32, s32, s32, s32))Snd_PlaySEEx_8013497C)(D_80140370_seBank, (s16)v >> 8, v & 0xFF, x, y, 0x1000);
            }
        }
    }
}
