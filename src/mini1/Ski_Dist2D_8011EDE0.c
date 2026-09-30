#include "ctx.h"

extern s16 D_80138724[];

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
        return (D_80138724[(x << 7) / y] * y) >> 8;
    }
    return (D_80138724[(y << 7) / x] * x) >> 8;
}
