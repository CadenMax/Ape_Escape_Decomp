#include "ctx.h"

s32 Ski_GetShadowCell_8011DB24(s32 buf, s16 x, s16 y, s16 w, s16 h) {
    s32 stride;
    s32 row;

    if (buf == 0) {
        return 0;
    }

    stride = (w + 3) >> 2;

    if ((u16)x < w && (u16)y < h) {
        row = y + 1;
        row = h - row;
        buf = ((u8 *)buf)[row * stride + (x >> 2)];
        buf >>= 6 - (x & 3) * 2;
        return buf & 3;
    }

    return 0;
}
