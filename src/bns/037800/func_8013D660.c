#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s16 x;
    u8 pad26[2];
    s16 y;
    u8 pad2A[2];
    s16 z;
} Obj;

extern u16 D_800AE9D0;
extern u32 D_800EC410;
extern u8 D_801426C0[];
extern u8 D_801426CC[];
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void func_80070310(SVECTOR *, void *);

s32 func_8013D660(Obj *obj, s32 arg1) {
    SVECTOR v;
    s32 i;
    u16 t;

    for (i = 4; i != 0; i--) {
        t = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = t;
        v.vx = obj->x + ((s32)((t >> 8) - 0x80) / 2);
        v.vy = obj->y;
        t = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = t;
        v.vz = obj->z + ((s32)((t >> 8) - 0x80) / 2);
        Effect_SpawnFrom_8006974C(0xCA, &v, D_801426C0, 0);
    }
    if (arg1 != 0 && !(D_800EC410 & 1)) {
        v.vx = obj->x;
        v.vy = obj->y;
        v.vz = obj->z;
        func_80070310(&v, D_801426CC);
    }
}
