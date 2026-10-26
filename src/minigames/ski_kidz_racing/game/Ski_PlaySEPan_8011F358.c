// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Snd_PlaySEEx_8013497C
#include "ctx.h"
#include "ski.h"

// Declared as returning s32 and taking bank, prog, key, volL, volR and pitch as s32 (the definition returns s16 and
// takes u8, u8, u8, s16, s16 and s16): the shipped code in this file needs it.
s32 Snd_PlaySEEx_8013497C(s32 bank, s32 prog, s32 key, s32 volL, s32 volR, s32 pitch);

extern u16 D_8013986C_seTable[];
extern s16 D_80140370_seBank;
extern u16 D_8014040C_options;

s16 Ski_PlaySEPan_8011F358(s16 idx, s16 x, s16 y, s16 z) {
    u16 v;
    s16 sv;
    s32 m;

    if ((u16)idx >= 0x18 || (sv = v = D_8013986C_seTable[idx]) < 0) {
        return -1;
    }

    if (!(D_8014040C_options & 2)) {
        m = (x + y) >> 1;
        y = m;
        x = m;
    }

    return Snd_PlaySEEx_8013497C(D_80140370_seBank, sv >> 8, v & 0xFF, x, y, z);
}
