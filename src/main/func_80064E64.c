#include "ctx.h"

typedef struct {
    char pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad2[0x60 - 0x30];
    u16 unk60;
    char pad3[2];
    u16 unk64;
} StructEC2A0;

extern StructEC2A0 D_800EC2A0_player;
extern s32 func_80043420(s32, s32, s32);

s32 func_80064E64(void) {
    s16 result;
    result = (s16)func_80043420(D_800EC2A0_player.unk24 - ((s32)(D_800EC2A0_player.unk60 << 16) >> 21), D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C - ((s32)(D_800EC2A0_player.unk64 << 16) >> 21));
    return result < (D_800EC2A0_player.unk28 + 0x100);
}
