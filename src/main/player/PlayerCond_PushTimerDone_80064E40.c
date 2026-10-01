#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

s32 PlayerCond_PushTimerDone_80064E40(void) {
    u16 timer;

    timer = D_800EC2A0_player.pushDir.pad - 1;
    D_800EC2A0_player.pushDir.pad = timer;
    return (timer << 0x10) == 0;
}
