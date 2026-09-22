#include "ctx.h"

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    s16 unk5C;
    u8 pad5E[0x16];
    s32 unk74;
    s32 unk78;
    u8 pad7C[0x3];
    u8 unk7F;
    u8 pad80;
    u8 unk81;
    u8 pad82[0x6];
    u16 *unk88;
    u8 pad8C[0x2];
    u8 unk8E;
    u8 unk8F;
    u8 pad90[0x10];
    s16 unkA0;
    u8 padA2[0xE];
    s16 unkB0;
    u8 padB2[0x2E];
    u32 unkE0;
} Obj;

extern s32 D_80141154;
extern s32 D_80141150;
extern s32 func_80057160(Obj *, s32, s32);
extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);

void func_8013D95C(Obj *obj) {
    obj->unkB0 = 0x2D;
    obj->unk4A = -0x4000;
    obj->unk46 = 0x3E8;
    obj->unkA0 = 300;
    obj->unk81 = 4;
    obj->unk44 = 300;
    obj->unk48 = 0;
    obj->unkE0 &= ~0x1000;
    obj->unkE0 &= ~0x8000;
    obj->unk8F = 0;
    obj->unk8E = 0;
    obj->unkE0 &= ~0x40;
    D_80141154 = 0;
    obj->unkE0 |= 0x2200;
    obj->unk74 = func_80057160(obj, 0xD, -1);
    obj->unk78 = func_80057160(obj, 6, 0x3E);
    func_80058658(obj, 0);
    func_8005868C(obj, 1);
    D_80141150 = 0;
    obj->unk7F = 0;
    obj->unk5C = *obj->unk88;
}
