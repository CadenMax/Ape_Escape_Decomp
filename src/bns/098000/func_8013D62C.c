#include "ctx.h"

typedef struct Actor {
    char pad[0x74];
    s32 unk74;
} Actor;

extern void Effect_SpawnFrom_8006974C(s32, s32, void *, s32);
extern u8 D_801409FC[];

void func_8013D62C(Actor *arg0) {
    s32 temp_s1;

    temp_s1 = arg0->unk74;
    Effect_SpawnFrom_8006974C(0xCA, temp_s1, D_801409FC, 0);
    Effect_SpawnFrom_8006974C(0xCB, temp_s1, D_801409FC, 0);
}
