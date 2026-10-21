#include "ctx.h"


typedef struct {
    u16 x;
    u16 y;
    s32 a;
} Out;

extern u8 D_800E7980_viewMatrix[];
extern s16 D_800B4E10_offscreenFarZ;
extern s16 D_800B4E12_offscreenFarZWide;
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern s32 RotTransPers(SVECTOR *, Out *, s32 *, s32 *);

s32 Obj_IsOffscreen_80051430(VECTOR *pos, s32 yOffset, s32 wide) {
    SVECTOR sv;
    Out scr;
    s32 z;
    s16 margin;
    s16 lim;
    s32 lo;
    u16 x;
    u16 y;
    s16 v;

    SetRotMatrix(D_800E7980_viewMatrix);
    SetTransMatrix(D_800E7980_viewMatrix);
    sv.vx = pos->vx;
    sv.vy = pos->vy - yOffset;
    sv.vz = pos->vz;
    z = RotTransPers(&sv, &scr, &scr.a, &scr.a);
    x = scr.x;
    y = scr.y;

    if (wide != 0) {
        lim = D_800B4E12_offscreenFarZWide;
        margin = 500;
    } else {
        margin = 0;
        lim = D_800B4E10_offscreenFarZ;
    }

    if ((v = x, v < -100 - margin) || margin + 0x1E4 < v || (v = y, v < -100 - margin) || margin + 0x164 < v || lim < z || z <= 0) {
        return 1;
    }

    return 0;
}
