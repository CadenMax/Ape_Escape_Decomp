#include "ctx.h"

typedef struct UnkEC2A0 {
    /* 0x000 */ char pad0[0x24];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ char pad30[0xF4];
    /* 0x124 */ s32 unk124;
    /* 0x128 */ char pad128[0xE];
    /* 0x136 */ s16 unk136;
} UnkEC2A0;

extern UnkEC2A0 D_800EC2A0_player;
extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 func_80065378(void) {
    s32 ret;
    s16 temp;

    ret = 0;
    if (D_800EC2A0_player.unk136 != 0) {
        temp = func_80043420(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28 + D_800EC2A0_player.unk124 / 4096, D_800EC2A0_player.unk2C);
        if (temp < D_800EC2A0_player.unk28 + (D_800EC2A0_player.unk124 / 4096) * 3) {
            ret = 1;
        }
    }
    return ret;
}
