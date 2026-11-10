// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Snd_PlaySEEx_8013497C
#include "ctx.h"
#include "ski.h"

// Declared as taking bank, prog, key, volL, volR and pitch as s32 (the definition takes u8, u8, u8, s16, s16 and
// s16): the shipped code in this file needs it.
s16 Snd_PlaySEEx_8013497C(s32 bank, s32 prog, s32 key, s32 volL, s32 volR, s32 pitch);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80140294_playerSEVolL[4] = { 4096, 1024, 4096, 2560 };
s16 D_8014029C_playerSEVolR[4] = { 1024, 4096, 2560, 4096 };

// Data other files use too (declared in their headers), defined in the file that owns it.
// 0x18 entries: Ski_PlaySEPan_8011F358 rejects an index >= 0x18 (0xFFFF = none).
u16 D_8013986C_seTable[0x18] = {
    0x102, 0x100, 0x102, 0x103, 11, 12, 10, 14, 15, 12, 7, 8,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 9, 6, 9, 5, 0, 3, 0xFFFF, 0xFFFF,
};
u16 D_8014040C_options = 0;

void Ski_PlayPlayerSE_8011E8FC(s16 idx, s16 se) {
    u16 v;
    s16 x;
    s16 y;

    if (!(D_801403F8_raceFlags & SKI_RACE_MATCH_RACE) || !(D_8014040C_options & SKI_OPTION_STEREO)) {
        if ((u16)se < 0x18) {
            v = D_8013986C_seTable[se];
            if ((s16)v >= 0) {
                Snd_PlaySEEx_8013497C(D_80140370_seBank, (s16)v >> 8, v & 0xFF, 0x1000, 0x1000, 0x1000);
            }
        }
    } else {
        x = D_80140294_playerSEVolL[idx];
        y = D_8014029C_playerSEVolR[idx];

        if ((u16)se < 0x18) {
            v = D_8013986C_seTable[se];
            if ((s16)v >= 0) {
                Snd_PlaySEEx_8013497C(D_80140370_seBank, (s16)v >> 8, v & 0xFF, x, y, 0x1000);
            }
        }
    }
}
