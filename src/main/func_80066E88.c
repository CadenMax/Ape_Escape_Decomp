#include "ctx.h"

typedef struct Struct800EC2A0 {
    char pad0[0xB4];
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
    s16 unkBE;
    char padC0[0x20];
    s32 unkE0;
} Struct800EC2A0;

typedef struct Struct800EC410 {
    char pad0[0x8158];
    u16 unk8158;
} Struct800EC410;

extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800EC410 D_800EC410;

void func_80066E88(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    D_800EC2A0_player.unkB4 = arg0;
    D_800EC2A0_player.unkB6 = arg1;
    D_800EC2A0_player.unkB8 = arg2;
    D_800EC2A0_player.unkBC = arg3;
    D_800EC2A0_player.unkBE = arg4 - 0x100;
    D_800EC2A0_player.unkBA = arg5;
    if (D_800EC410.unk8158 != 5) {
        D_800EC2A0_player.unkE0 |= 2;
    }
}
