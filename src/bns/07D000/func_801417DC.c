#include "ctx.h"

typedef struct Actor801417DC {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x8];
    s16 unk14;
    s16 unk16;
} Actor801417DC;

typedef struct UnkEC2A0 {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
} UnkEC2A0;

extern UnkEC2A0 D_800EC2A0_player;

extern void Sound_StopSE_80088144(s32, s32);
extern void func_80087C7C(s32, s32, s32, s32);
extern s32 func_800879B8(s32, s32);

s32 func_801417DC(Actor801417DC *arg0) {
    s32 temp_a1;
    s32 temp_a1_2;

    temp_a1 = arg0->unk16;
    if (temp_a1 >= 0) {
        if ((arg0->unkA < D_800EC2A0_player.unk28) || (D_800EC2A0_player.unk2C >= 0xE01)) {
            Sound_StopSE_80088144(0xB0, temp_a1);
            arg0->unk16 = -1;
        } else if (D_800EC2A0_player.unk2C < 0x600) {
            func_80087C7C(0xB0, temp_a1, 0x800, 0x800);
        } else {
            func_80087C7C(0xB0, temp_a1, 0xE00 - D_800EC2A0_player.unk2C, 0x800);
        }
    } else if ((D_800EC2A0_player.unk28 < arg0->unkA) && (D_800EC2A0_player.unk2C < 0xE00)) {
        arg0->unk16 = func_800879B8(1, 0xB0);
    }
    temp_a1_2 = arg0->unk14;
    if (temp_a1_2 >= 0) {
        if ((D_800EC2A0_player.unk2C >= 0xE00) || (D_800EC2A0_player.unk28 < -0xB00)) {
            Sound_StopSE_80088144(0x7C, temp_a1_2);
            arg0->unk14 = -1;
        } else if (D_800EC2A0_player.unk2C < 0x600) {
            func_80087C7C(0x7C, temp_a1_2, 0x800, 0x800);
        } else {
            func_80087C7C(0x7C, temp_a1_2, 0xE00 - D_800EC2A0_player.unk2C, 0x800);
        }
    } else if ((D_800EC2A0_player.unk28 >= -0xAFF) || (D_800EC2A0_player.unk2C < 0xE00)) {
        arg0->unk14 = func_800879B8(1, 0x7C);
    }
    return 0;
}
