#include "ctx.h"
#include "ski.h"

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

    // Called through a cast where the bytes need it: it passes s32 where the function takes u8; it passes s32 where the function takes s16; it reads the s16 return value as s32.
    return ((s32 (*)(s32, s32, s32, s32, s32, s32))Snd_PlaySEEx_8013497C)(D_80140370_seBank, sv >> 8, v & 0xFF, x, y, z);
}
