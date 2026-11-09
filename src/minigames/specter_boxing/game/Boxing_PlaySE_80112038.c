#include "ctx.h"
#include "boxing.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_8012EB54_seTable[] = { 7, 256, 10, 11, 5, 6, 7, 0, 2, 3, 4, 0, 8, 1, 0, 0, 9, 10, 11, 0 };

s16 Boxing_PlaySE_80112038(s16 idx) {
    s16 v;

    if ((u16)idx < 0x18) {
        v = D_8012EB54_seTable[idx];
        if (v >= 0) {
            return Snd_PlaySE_80128DFC(D_80135DC6_seBank, (v >> 8), v & 0xFF);
        }
    }

    return -1;
}
