#include "ctx.h"

extern u16 D_8012EB54_seTable[];
extern s16 D_800BCEC2_seBank;
extern s32 D_800BCE00_options;
extern s32 Snd_PlaySEEx_80128E5C(s32, s32, s32, s32, s32, s32);

s16 Boxing_PlaySEPan_801120A0(s16 idx, s16 x, s16 y, s16 z) {
    u16 v;
    s16 sv;
    s32 m;

    if ((u16)idx >= 0x18 || (sv = v = D_8012EB54_seTable[idx]) < 0) {
        return -1;
    }
    if (!(D_800BCE00_options & 1)) {
        m = (x + y) >> 1;
        y = m;
        x = m;
    }
    return Snd_PlaySEEx_80128E5C(D_800BCEC2_seBank, sv >> 8, v & 0xFF, x, y, z);
}
