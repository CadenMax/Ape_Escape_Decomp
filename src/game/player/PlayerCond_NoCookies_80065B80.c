#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

s32 PlayerCond_NoCookies_80065B80(void) {
    u32 ret;

    ret = 0;

    if (D_800EC2A0_player.cookies <= 0) {
        ret = ret < ((D_800EC2A0_player.stateFlags & 0xF0) ^ 0xE0);
    }

    return ret;
}
