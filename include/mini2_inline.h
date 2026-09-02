/*
 * mini2_inline.h — static inline helpers shared by MINI2.EXE units.
 *
 * These live in a header rather than beside their caller because Mizuchi's C
 * scan indexes every function it finds in a src/ file and then resolves that
 * name against the image's object files. A `static __inline__` helper is fully
 * inlined, so it has NO symbol in the object, the scan fails with `Symbol
 * "<name>" not found in object file`, and — because index-codebase prints that
 * as an Error but still exits 0 — the whole image's index aborts silently. The
 * next batch then runs with a stale mizuchi-db.json and dies at the atlas
 * guard. One inlined helper retires an entire image that way (mini2,
 * 2026-09-02).
 *
 * Moving the helper here is NOT what fixes that -- the scan reads headers too,
 * and only changed its complaint to `Unknown file magic`. What fixes it is
 * `include` being in the config's excludeFromScan (see _image_subs in ape.py).
 * The header is still the right home for a shared helper; just do not expect
 * the move alone to hide it from the scan.
 *
 * Keep C89 and GCC 2.7.2-clean, like ctx.h.
 */
#ifndef MINI2_INLINE_H
#define MINI2_INLINE_H

extern s16 D_8012D108[];

/* 2D distance via the 1024-entry arctan/scale table at D_8012D108. */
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

#endif
