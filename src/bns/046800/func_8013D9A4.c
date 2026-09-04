#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x66];
    s16 unk96;
} Actor;

extern u32 D_800EC410;
extern u8 D_800B1E04;

extern s32 func_80079858(s32, s32, s32);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_800702E4(Vec3s *, u8 *, s32, s32, s32);

void func_8013D9A4(Actor *actor, s32 arg1, s32 arg2) {
    Vec3s sp18;
    s32 temp;
    s32 val;
    s32 res;
    s32 lim;
    u32 m;

    temp = arg2 + arg1;
    if ((u32) (func_80079858(actor->unk24, temp, actor->unk2C) & 0xFFFF) >> 12 == 1) {
        val = actor->unk96 + arg1;
        if (val < 0) {
            val = -val;
        }
        if (val < 0x300) {
            res = func_80056C78(actor, 0, 0, 0) - 0x96;
            lim = temp + 0x12C;
            if (res < lim) {
                actor->unk28 = res;
                return;
            }
            actor->unk28 = lim;
            actor->unk96 = actor->unk96 + arg1;
        }
    } else {
        m = D_800EC410;
        m = m % 30;
        if (m == 0 || m == 5) {
            sp18.x = actor->unk24;
            sp18.y = -0x8E4;
            sp18.z = actor->unk2C;
            func_800702E4(&sp18, &D_800B1E04, 1, 0, 0);
        }
    }
}
