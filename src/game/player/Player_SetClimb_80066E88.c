#include "ctx.h"
#include "player.h"
#include "game.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

void Player_SetClimb_80066E88(s16 x, s16 y, s16 z, s16 radius, s32 height, s32 toLedge) {
    D_800EC2A0_player.climbX = x;
    D_800EC2A0_player.climbY = y;
    D_800EC2A0_player.climbZ = z;
    D_800EC2A0_player.climbRadius = radius;
    D_800EC2A0_player.climbHeight = height - 0x100;
    D_800EC2A0_player.climbToLedge = toLedge;

    if (D_800EC410_game.playerMode != 5) {
        D_800EC2A0_player.flags |= 2;
    }
}
