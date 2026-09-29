#include "ctx.h"

typedef struct {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x12C - 0x2C];
    s32 unk12C;
    char pad130[0x136 - 0x130];
    s16 unk136;
} UnkStruct_800EC2A0;

extern UnkStruct_800EC2A0 D_800EC2A0_player;

s32 func_80065344(void) {
    s32 ret;

    ret = 0;
    if (D_800EC2A0_player.unk12C <= D_800EC2A0_player.unk28) {
        ret = D_800EC2A0_player.unk136 != 0;
    }
    return ret;
}
