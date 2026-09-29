#include "ctx.h"

typedef struct P2 {
    s16 x;
    s16 y;
} P2;

typedef struct Trig {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Trig;

typedef struct Cam {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam;

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Thing {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} Thing;

typedef struct Big {
    u8 pad0[0x8214];
    Thing *unk8214;
} Big;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Cam D_800EC2A0_player;
extern Big D_800EC410;

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_80046638(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern s32 func_80093928(s32, Thing *, SVECTOR *);
extern void func_80066F4C(SVECTOR *, s32);

s32 func_80093820(Obj *o) {
    Thing *e;

    e = &D_800EC410.unk8214[o->unk4];
    e->unk18 |= 0x8000;
    o->unk2 = 0;
    o->unk6 = 0;
    return 0;
}

s32 func_80093868(Obj *o) {
    Thing *e;
    SVECTOR v;

    e = &D_800EC410.unk8214[o->unk4];
    switch (o->unk2) {
    case 0:
        if (func_80093928(o->unk8, e, &v) != 0) {
            o->unk2 = 1;
            o->unk6 = 0x1E;
            func_80066F4C(&v, 0x1E);
        }
        break;
    case 1:
        if (--o->unk6 < 0) {
            o->unk2 = 0;
        }
        break;
    }
    return 0;
}
