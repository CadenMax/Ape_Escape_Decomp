#include "ctx.h"

typedef struct UnkStruct800EC2A0 {
    s8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s8 pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s8 pad66[0x120 - 0x66];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} UnkStruct800EC2A0;

extern UnkStruct800EC2A0 D_800EC2A0_player;
extern void func_800661F8(void);

void func_8006633C(void) {
    D_800EC2A0_player.unk24 -= D_800EC2A0_player.unk60 / 32;
    D_800EC2A0_player.unk2C -= D_800EC2A0_player.unk64 / 32;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.unk128 = 0;
    D_800EC2A0_player.unk124 = 0;
    D_800EC2A0_player.unk28 += 0x100;
    func_800661F8();
}
