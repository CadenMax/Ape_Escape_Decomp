#include "ctx.h"

typedef struct Struct800EC2A0 {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    char pad3C[0x104 - 0x3C];
    u16 unk104;
    u16 unk106;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

s32 func_80065C10(void) {
    s32 var_a0;

    var_a0 = 0;
    if (((u32) (D_800EC2A0_player.unk30 + 4) < 9U) && ((u32) (D_800EC2A0_player.unk38 + 4) < 9U) &&
        ((u32) (u16) (D_800EC2A0_player.unk106 + 0xFF) < 0x1FFU)) {
        var_a0 = (u32) (u16) (D_800EC2A0_player.unk104 + 0xFF) < 0x1FFU;
    }
    return var_a0;
}
