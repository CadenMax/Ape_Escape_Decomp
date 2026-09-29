#include "ctx.h"

typedef struct UnkStruct800EC2A0 {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x34 - 0x2C];
    s32 unk34;
    char pad38[0x12C - 0x38];
    s32 unk12C;
} UnkStruct800EC2A0;

extern UnkStruct800EC2A0 D_800EC2A0_player;

s32 func_800654D4(void) {
    s32 var_a1;

    var_a1 = 0;
    if ((D_800EC2A0_player.unk28 + 0x40) < D_800EC2A0_player.unk12C) {
        var_a1 = (D_800EC2A0_player.unk34 < 0x11) ^ 1;
    }
    return var_a1;
}
