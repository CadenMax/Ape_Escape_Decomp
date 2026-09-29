#include "ctx.h"

typedef struct {
    char pad0[0x60];
    s16 unk60;
    char pad1[2];
    s16 unk64;
    char pad2[0x108 - 0x66];
    s32 unk108;
    char pad3[4];
    s32 unk110;
} UnkStruct_800EC2A0;

extern UnkStruct_800EC2A0 D_800EC2A0_player;

void func_80066148(void) {
    D_800EC2A0_player.unk108 = D_800EC2A0_player.unk108 + (D_800EC2A0_player.unk60 << 5);
    D_800EC2A0_player.unk110 = D_800EC2A0_player.unk110 + (D_800EC2A0_player.unk64 << 5);
}
