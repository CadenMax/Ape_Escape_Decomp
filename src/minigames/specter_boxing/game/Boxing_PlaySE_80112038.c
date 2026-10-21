#include "ctx.h"

extern s16 D_8012EB54_seTable[];
extern s16 D_80135DC6_seBank;
extern s32 Snd_PlaySE_80128DFC(s32, s32, s32);

s16 Boxing_PlaySE_80112038(s16 idx) {
    s16 v;

    if ((u16)idx < 0x18) {
        v = D_8012EB54_seTable[idx];
        if (v >= 0) {
            return Snd_PlaySE_80128DFC(D_80135DC6_seBank, (s8)(v >> 8), v & 0xFF);
        }
    }

    return -1;
}
