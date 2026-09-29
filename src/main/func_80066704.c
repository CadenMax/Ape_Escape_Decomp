#include "ctx.h"

typedef struct {
    char pad[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

void func_80066704(void) {
    s32 a0;
    s32 v1;

    a0 = D_800EC2A0_player.unk64;
    v1 = D_800EC2A0_player.unk60;
    D_800EC2A0_player.unk62 = 0;
    D_800EC2A0_player.unk60 = a0;
    D_800EC2A0_player.unk64 = -v1;
}
