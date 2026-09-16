#include "ctx.h"

extern s16 D_8012EB54[];
extern s16 D_800BCEC2;
extern s32 func_80128DFC(s32, s32, s32);

s16 func_80112038(s16 idx) {
    s16 v;

    if ((u16)idx < 0x18) {
        v = D_8012EB54[idx];
        if (v >= 0) {
            return func_80128DFC(D_800BCEC2, (s8)(v >> 8), v & 0xFF);
        }
    }
    return -1;
}
