// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Snd_PlaySEEx_8013497C
#include "ctx.h"
#include "ski.h"

// Declared as returning s32 and taking bank, prog, key, volL, volR and pitch as s32 (the definition returns s16 and
// takes u8, u8, u8, s16, s16 and s16): the shipped code in this file needs it.
s32 Snd_PlaySEEx_8013497C(s32 bank, s32 prog, s32 key, s32 volL, s32 volR, s32 pitch);

extern s16 D_8013986C_seTable[];
extern s16 D_80140370_seBank;

s16 Ski_PlaySE_8011F2E0(s16 idx) {
    s16 v;

    if ((u16)idx < 0x18) {
        v = D_8013986C_seTable[idx];
        if (v >= 0) {
            return Snd_PlaySEEx_8013497C(D_80140370_seBank, (v >> 8), v & 0xFF, 0x1000, 0x1000, 0x1000);
        }
    }

    return -1;
}
