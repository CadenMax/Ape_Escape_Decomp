#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Actor;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 D_800EC410;
extern s32 D_801409FC;

extern void Effect_SpawnFrom_8006974C(s32 arg0, Vec3s *arg1, s32 *arg2, s32 arg3);

void func_8013F6FC(Actor *arg0) {
    Vec3s sp;
    s32 temp_a0;

    sp.x = arg0->unk24 - ((s32) (arg0->unk60 * 0x7D) >> 0xB);
    sp.y = arg0->unk28 - 0xC8;
    temp_a0 = D_800EC410 & 3;
    sp.z = arg0->unk2C - ((s32) (arg0->unk64 * 0x7D) >> 0xB);
    if (temp_a0 == 0) {
        Effect_SpawnFrom_8006974C(0xC8, &sp, &D_801409FC, 0);
    } else if (temp_a0 == 2) {
        Effect_SpawnFrom_8006974C(0xC9, &sp, &D_801409FC, 0);
    }
}
