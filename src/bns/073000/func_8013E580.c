#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x74];
    SVECTOR *unk74;
    SVECTOR *unk78;
    u8 pad7C[0x4];
    u8 unk80;
    u8 pad81[0x48];
    u8 unkC9;
    u8 padCA[0x16];
    u32 unkE0;
} Obj;

extern u8 D_801418F8[];
extern u16 D_800EC410;
extern void func_8013E310(Obj *, void *, s32, s32);
extern void func_8013E49C(Obj *, SVECTOR *);
extern s32 func_8005830C(Obj *, s32);
extern s16 func_8013D770(void);
extern void func_8006F2D4(SVECTOR *, u8 *, s32);
extern void func_8013E260(Obj *);

void func_8013E580(Obj *o) {
    SVECTOR v;
    SVECTOR *a;
    SVECTOR *b;

    a = o->unk74;
    b = o->unk78;
    v.vx = (a->vx + b->vx) / 2;
    v.vy = (a->vy + b->vy) / 2;
    v.vz = (a->vz + b->vz) / 2;
    switch (o->unk80) {
    case 6:
        func_8013E310(o, &v, 0x78 - o->unkC9 * 24, 0x78 - o->unkC9 * 24);
        o->unkE0 &= ~1;
        break;
    case 7:
        func_8013E49C(o, &v);
        break;
    default:
        if (o->unkE0 & 1) {
            if (func_8005830C(o, 0) == 6 && func_8013D770() == 0) {
                func_8013E310(o, D_801418F8, 0x78, 0x78);
                func_8006F2D4(&v, D_801418F8, D_800EC410);
                break;
            }
            func_8013E260(o);
            o->unkE0 &= ~1;
        }
        break;
    }
}
