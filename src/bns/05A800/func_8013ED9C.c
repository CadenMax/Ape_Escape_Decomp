#include "ctx.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

typedef struct Actor {
    u8 pad0[0x1C];
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 pad22[0x48 - 0x22];
    s16 unk48;
    s16 unk4A;
} Actor;

extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80058240(Actor *, s16, s16, s16, s32, s32, s32);

s32 func_8013ED9C(Actor *actor, s32 arg1, s32 arg2) {
    Vec3u v;

    if (arg2 == 2) {
        Obj_PlaySE_80055424(actor, 0x79);
    }
    v.x = actor->unk1C;
    v.y = actor->unk1E;
    v.z = actor->unk20;
    func_80058240(actor, (s16) (arg2 * 280 / arg1), (s16) v.x, (s16) v.y, (s16) v.z, actor->unk48, actor->unk4A);
    return arg2 == arg1;
}
