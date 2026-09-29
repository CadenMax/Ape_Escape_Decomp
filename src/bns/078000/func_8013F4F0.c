#include "ctx.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

typedef struct Entity {
    u8 unk00[0x1C];
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 unk22[0x26];
    s16 unk48;
    s16 unk4A;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80058240(Entity *, s16, s32, s32, s32, s32, s32);

s32 func_8013F4F0(Entity *arg0, s32 arg1, s32 arg2) {
    Vec3u sp20;

    if (arg2 == 2) {
        Obj_PlaySE_80055424(arg0, 0x79);
    }
    sp20.x = arg0->unk1C;
    sp20.y = arg0->unk1E;
    sp20.z = arg0->unk20;
    func_80058240(arg0, (s16) ((arg2 * 0x118) / arg1), (s16) sp20.x, (s16) sp20.y, (s16) sp20.z, arg0->unk48, arg0->unk4A);
    return arg2 == arg1;
}
