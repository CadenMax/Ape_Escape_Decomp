#include "ctx.h"


typedef struct {
    u16 x;
    u16 y;
    s32 a;
} Out;

extern u8 D_800E7980_viewMatrix[];
extern s16 D_800B4E10;
extern s16 D_800B4E12;
extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern s32 func_80031350(SVECTOR *, Out *, s32 *, s32 *);

s32 Obj_IsOffscreen_80051430(VECTOR *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    Out sp18;
    s32 z;
    s32 m;
    s16 lim;
    s32 lo;
    u16 x;
    u16 y;
    s16 v;

    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    sp10.vx = arg0->vx;
    sp10.vy = arg0->vy - arg1;
    sp10.vz = arg0->vz;
    z = func_80031350(&sp10, &sp18, &sp18.a, &sp18.a);
    x = sp18.x;
    y = sp18.y;
    if (arg2 != 0) {
        lim = D_800B4E12;
        do {
            m = 500;
        } while (0);
    } else {
        m = 0;
        lim = D_800B4E10;
    }
    if ((v = x, v < -100 - m) || m + 0x1E4 < v || (v = y, v < -100 - m) || m + 0x164 < v || lim < z || z <= 0) {
        return 1;
    }
    return 0;
}
