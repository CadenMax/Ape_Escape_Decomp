#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Foo {
    u8 pad0[0x1C];
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 pad22[0x48 - 0x22];
    s16 unk48;
    s16 unk4A;
} Foo;

extern void Obj_PlaySE_80055424(Foo *, s32);
extern void func_80058240(Foo *, s16, s16, s16, s32, s32, s32);

s32 func_8013EC28(Foo *arg0, s32 arg1, s32 arg2) {
    Vec3s rot;

    if (arg2 == 2) {
        Obj_PlaySE_80055424(arg0, 0x79);
    }
    rot.x = arg0->unk1C;
    rot.y = arg0->unk1E;
    rot.z = arg0->unk20;
    func_80058240(arg0, (s16)((arg2 * 0x118) / arg1), rot.x, rot.y, rot.z, arg0->unk48, arg0->unk4A);
    return arg2 == arg1;
}
