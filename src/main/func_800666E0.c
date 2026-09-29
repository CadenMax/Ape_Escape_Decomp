#include "ctx.h"

typedef struct {
    s8 pad[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;

void func_800666E0(void) {
    s32 temp_a0;
    s32 temp_v1;

    temp_v1 = D_800EC2A0_player.unk64;
    temp_a0 = D_800EC2A0_player.unk60;
    D_800EC2A0_player.unk62 = 0;
    D_800EC2A0_player.unk60 = (s16) -temp_v1;
    D_800EC2A0_player.unk64 = temp_a0;
}
