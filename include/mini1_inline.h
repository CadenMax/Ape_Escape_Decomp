/*
 * mini1_inline.h — static inline helpers shared by MINI1.EXE units. Kept in
 * a header for the same reason as mini2_inline.h (Mizuchi's C scan indexes
 * every function in src/ and would choke on an inlined helper with no
 * symbol). Keep C89 and GCC 2.7.2-clean, like ctx.h.
 */
#ifndef MINI1_INLINE_H
#define MINI1_INLINE_H

extern s16 D_80138724_hypotTable[];

/* 2D distance via the 128-entry scale table at D_80138724_hypotTable (MINI2's dist2d
 * uses a 1024-entry table; the shifts differ). */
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
        return (D_80138724_hypotTable[(x << 7) / y] * y) >> 8;
    }
    return (D_80138724_hypotTable[(y << 7) / x] * x) >> 8;
}

#endif
