#include "ctx.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s16 D_80138724_hypotTable[];

s32 Ski_Dist2D_8011EDE0(s32 x, s32 y) {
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
        return (D_80138724_hypotTable[(x << 7) / y] * y) >> 8;
    }

    return (D_80138724_hypotTable[(y << 7) / x] * x) >> 8;
}
