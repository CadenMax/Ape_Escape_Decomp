#include "ctx.h"
#include "player.h"
#include "game.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410;

void Player_SetClimb_80066E88(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    D_800EC2A0_player.unkB4 = arg0;
    D_800EC2A0_player.unkB6 = arg1;
    D_800EC2A0_player.unkB8 = arg2;
    D_800EC2A0_player.unkBC = arg3;
    D_800EC2A0_player.unkBE = arg4 - 0x100;
    D_800EC2A0_player.unkBA = arg5;
    if (D_800EC410.unk8158 != 5) {
        D_800EC2A0_player.flags |= 2;
    }
}
