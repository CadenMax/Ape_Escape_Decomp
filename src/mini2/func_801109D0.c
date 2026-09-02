#include "ctx.h"

extern s16 D_8012D108[];

static __inline__ s32 dist2d(s32 x, s32 y) {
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
        return (D_8012D108[(x << 10) / y] * y) >> 10;
    }
    return (D_8012D108[(y << 10) / x] * x) >> 10;
}

s32 func_801109D0(s32 x, s32 y, s32 z) {
    return dist2d(dist2d(x, y), z);
}
