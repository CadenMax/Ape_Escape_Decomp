#include "ctx.h"

typedef struct {
    u8 unk0[0x10];
    u16 vx;                             // SVECTOR at 0x1F800010 (VectorNormalSS)
    u16 vy;                             // SVECTOR at 0x1F800010 (VectorNormalSS)
    u16 vz;                             // SVECTOR at 0x1F800010 (VectorNormalSS)
} Spad;

extern s32 VectorNormalSS(u16 *, u16 *);

// Pulls each 2D point (8-byte stride) outside radius radius of centre center (packed x/y) back onto the circle. No callers.
void Vec_ClampPointsToCircle_8001F4F4(u16 *pts, s32 count, s32 center, s32 radius) {
    Spad *sp;
    s32 sq;
    s32 i;
    s32 x;
    s32 y;

    sp = (Spad *)0x1F800000;
    x = (s16)center;
    y = center >> 16;
    sp->vz = 0;
    sq = radius * radius;

    for (i = 0; i < count; i++) {
        sp->vx = pts[0] - x;
        sp->vy = pts[1] - y;

        if (sq < VectorNormalSS(&sp->vx, &sp->vx)) {
            pts[0] = x + (((s16)sp->vx * radius) >> 12);
            pts[1] = y + (((s16)sp->vy * radius) >> 12);
        }

        pts += 4;
    }
}
