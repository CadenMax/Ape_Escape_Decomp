#include "ctx.h"

typedef struct Obj {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0xC];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x30];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 pad64[0x14];
    /* 0x78 */ s16 unk78;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 unk7C;
} Obj;

typedef struct HwBlk {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ s16 unk10;
} HwBlk;

typedef struct GfxCtx {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void *unk8;
} GfxCtx;

extern Obj *D_800B4E84;
extern GfxCtx D_800EC410;
extern SVECTOR D_800F4BF0[3];
extern s32 D_800E7DC0;

extern s32 func_80043420(s32, s32, s32);
extern s32 func_80079858(s32, s32, s32);
extern void func_80014824(s32 *, s32);
extern s32 func_8002FB70(s32);
extern void func_80015524(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Model_Draw_80017CF4(void *, s32 *, Obj *);

void func_8014163C(void) {
    Obj *obj;
    s32 lim;
    s32 base;
    s32 saved;
    s32 y;

    obj = D_800B4E84;
    lim = func_80043420(obj->unk24, obj->unk28, obj->unk2C);
    if ((s32) ((func_80079858(obj->unk24, obj->unk28, obj->unk2C) & 0xFFFF) >> 12) == 1) {
        y = obj->unk28;
        base = (s16) ((HwBlk *) 0x1F8003D4)->unkA - ((HwBlk *) 0x1F8003D4)->unk10;
        if ((y - base) > 0x20) {
            obj->unk28 = y - 0xC;
        } else {
            obj->unk28 = base + 0x20;
        }
        obj->unk78 = obj->unk24;
        obj->unk7A = obj->unk28;
        obj->unk7C = obj->unk2C;
    } else if (obj->unk28 >= lim) {
        obj->unk24 = obj->unk78;
        obj->unk28 = obj->unk7A;
        obj->unk2C = obj->unk7C;
    }

    func_80014824(&obj->unk60, obj->unk14);
    saved = obj->unk28;
    obj->unk28 += func_8002FB70(D_800EC410.unk0 << 6) >> 9;

    D_800F4BF0[0].vx = 0;
    D_800F4BF0[0].vy = 0x800;
    D_800F4BF0[0].vz = 0;
    D_800F4BF0[1].vx = 0x400;
    D_800F4BF0[1].vy = 0;
    D_800F4BF0[1].vz = -0x480;
    D_800F4BF0[2].vx = 0x400;
    D_800F4BF0[2].vy = 0;
    D_800F4BF0[2].vz = -0x380;

    func_80015524(obj, 1);
    Model_ProjectVerts_80016A80(obj);
    Model_Draw_80017CF4(D_800EC410.unk8, &D_800E7DC0, obj);
    obj->unk28 = saved;
}
