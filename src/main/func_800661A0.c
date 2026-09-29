#include "ctx.h"

typedef struct {
    char pad0[0x60];
    u16 unk60;
    char pad64[0x64 - 0x62];
    u16 unk64;
    char pad8C[0x8C - 0x66];
    u16 unk8C;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

void func_800661A0(void) {
    D_800EC2A0_player.unk8C = 0;
    D_800EC2A0_player.unk60 = (u16) -(s32) D_800EC2A0_player.unk60;
    D_800EC2A0_player.unk64 = (u16) -(s32) D_800EC2A0_player.unk64;
}
