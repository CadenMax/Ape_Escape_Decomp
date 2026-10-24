#include "ctx.h"

// Returns the 2-bit cell (x, y) of a packed bitmap `buf` that is w cells wide and h tall (four cells per byte, high
// bits first, rows stored bottom-up), 0 outside it or when buf is 0. Nothing calls it (no jal or address word in
// MINI1.EXE). Ski_BuildTerrain_80119268 inlines the same lookup on its darkening map (c -= c * v / 3).
s32 Ski_Get2BitCell_8011DB24(s32 buf, s16 x, s16 y, s16 w, s16 h) {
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
