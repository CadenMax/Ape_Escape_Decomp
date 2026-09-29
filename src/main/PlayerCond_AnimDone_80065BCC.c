#include "ctx.h"

typedef struct {
    char pad[0x5C];
    u16 unk5C;
    u16 unk5E;
    char pad2[0x8A - 0x60];
    u16 unk8A;
} Struct800EC2A0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkStruct8;

extern Struct800EC2A0 D_800EC2A0_player;

// Player condition 30: the state's animation has reached its end (frame +0x5C vs
// the state entry length). It closes every state's transition list.
s32 PlayerCond_AnimDone_80065BCC(void) {
    UnkStruct8 *base;
    s32 idx;
    s32 a1;
    s32 v0;
    s32 v1;

    a1 = 0 < D_800EC2A0_player.unk8A;
    idx = D_800EC2A0_player.unk5E & 0x7F;
    base = *(UnkStruct8 **)0x1F800048;
    v0 = D_800EC2A0_player.unk5C;
    v1 = base[idx].unk2;
    return v1 < (v0 + a1);
}
