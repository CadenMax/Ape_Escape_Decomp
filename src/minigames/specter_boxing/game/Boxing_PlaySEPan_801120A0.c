#include "ctx.h"
#include "boxing.h"

extern u16 D_8012EB54_seTable[];
extern s16 D_80135DC6_seBank;
extern s32 D_80135D04_options;

s16 Boxing_PlaySEPan_801120A0(s16 idx, s16 volL, s16 volR, s16 pitch) {
    u16 v;
    s16 sv;
    s32 m;

    if ((u16)idx >= 0x18 || (sv = v = D_8012EB54_seTable[idx]) < 0) {
        return -1;
    }

    if (!(D_80135D04_options & 1)) {
        m = (volL + volR) >> 1;
        volR = m;
        volL = m;
    }

    // Called through a cast where the bytes need it: it passes s32 where the function takes u8; it passes s32 where the function takes s16; it reads the s16 return value as s32.
    return ((s32 (*)(s32, s32, s32, s32, s32, s32))Snd_PlaySEEx_80128E5C)(D_80135DC6_seBank, sv >> 8, v & 0xFF, volL, volR, pitch);
}
