#include "ctx.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s16 D_8012D108_hypotTable[];

s32 Boxing_Hypot_80111B30(s32 x, s32 y) {
    if (x == 0 && y == 0) {
        return 0;
    }

    if (x < 0) {
        x = -x;
    }

    if (y < 0) {
        y = -y;
    }

    if (x < y) {
        return (D_8012D108_hypotTable[(x << 10) / y] * y) >> 10;
    }

    return (D_8012D108_hypotTable[(y << 10) / x] * x) >> 10;
}
