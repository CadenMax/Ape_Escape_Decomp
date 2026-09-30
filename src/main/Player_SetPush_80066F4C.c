#include "ctx.h"

typedef struct {
    s32 unk0;
    u16 unk4;
} Arg0Struct;

typedef struct {
    u8 pad[0xD8];
    s32 unkD8;
    u16 unkDC;
    s16 unkDE;
    u32 unkE0;
} Struct1;

extern s32 D_800EC378;
extern void Player_PushEffect_8006CEFC(s32 a0, s32 a1, s32 a2);

void Player_SetPush_80066F4C(Arg0Struct *arg0, s32 arg1) {
    u8 *v1;
    Struct1 *s1;
    s32 temp_a2;
    s32 temp_a0;

    v1 = (u8 *) &D_800EC378;
    v1 = v1 - 0xD8;
    s1 = (Struct1 *) v1;

    temp_a2 = arg0->unk0;
    temp_a0 = arg0->unk4;
    s1->unkDE = arg1;
    D_800EC378 = temp_a2;
    s1->unkDC = temp_a0;
    s1->unkE0 |= 8;
    Player_PushEffect_8006CEFC(temp_a0, arg1, temp_a2);
}
