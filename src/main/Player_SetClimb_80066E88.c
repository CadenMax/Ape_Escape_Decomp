#include "ctx.h"
#include "player.h"
#include "game.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

void Player_SetClimb_80066E88(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    D_800EC2A0_player.climbX = arg0;
    D_800EC2A0_player.climbY = arg1;
    D_800EC2A0_player.climbZ = arg2;
    D_800EC2A0_player.climbRadius = arg3;
    D_800EC2A0_player.climbHeight = arg4 - 0x100;
    D_800EC2A0_player.climbToLedge = arg5;
    if (D_800EC410_game.playerMode != 5) {
        D_800EC2A0_player.flags |= 2;
    }
}
