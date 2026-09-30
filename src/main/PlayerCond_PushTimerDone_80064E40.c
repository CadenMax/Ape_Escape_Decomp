#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

s32 PlayerCond_PushTimerDone_80064E40(void) {
    u16 temp_v0;

    temp_v0 = D_800EC2A0_player.unkD8.pad - 1;
    D_800EC2A0_player.unkD8.pad = temp_v0;
    return (temp_v0 << 0x10) == 0;
}
