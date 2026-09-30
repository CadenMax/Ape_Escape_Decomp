#include "ctx.h"

typedef struct {
    u8 unk0[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Spad;

extern s32 func_80030200(u16 *, u16 *);

// Pulls each 2D point (8-byte stride) outside radius arg3 of centre arg2 (packed x/y) back onto the circle. No callers.
void Vec_ClampPointsToCircle_8001F4F4(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Spad *sp;
    s32 sq;
    s32 i;
    s32 x;
    s32 y;

    sp = (Spad *)0x1F800000;
    x = (s16)arg2;
    y = arg2 >> 16;
    sp->unk14 = 0;
    sq = arg3 * arg3;
    for (i = 0; i < arg1; i++) {
        sp->unk10 = arg0[0] - x;
        sp->unk12 = arg0[1] - y;
        if (sq < func_80030200(&sp->unk10, &sp->unk10)) {
            arg0[0] = x + (((s16)sp->unk10 * arg3) >> 12);
            arg0[1] = y + (((s16)sp->unk12 * arg3) >> 12);
        }
        arg0 += 4;
    }
}
