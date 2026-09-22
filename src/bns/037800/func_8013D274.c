#include "ctx.h"

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    s16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[0x8];
    u16 *unk88;
    u16 unk8C;
    u8 pad8E[0x12];
    s16 unkA0;
    u8 padA2[0x3E];
    u32 unkE0;
} Obj;

extern void func_8005868C(Obj *, s32);
void func_8013D274(Obj *obj) {
    obj->unk46 = -0x12C;
    obj->unk4A = -0x3EFF;
    obj->unkA0 = 0xA0;
    obj->unk46 = -0x14A;
    obj->unk44 = 0xA0;
    obj->unk48 = 0;
    obj->unkE0 &= ~0x1000;
    obj->unkE0 &= ~1;
    if (obj->unk8C != 0) {
        func_8005868C(obj, 1);
    }
    obj->unk7F = 2;
    obj->unk5C = obj->unk88[4];
}
