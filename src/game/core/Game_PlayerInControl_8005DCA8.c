#include "ctx.h"
#include "player.h"
#include "game.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;

s32 Game_PlayerInControl_8005DCA8(void) {
    if ((u32) (D_800EC410_game.transitionReq.b - 3) < 3U) {
        if ((D_800EC2A0_player.state != 0x23) && (D_800EC2A0_player.state != 0x4A) &&
            (D_800EC2A0_player.state != 0x2D) && ((D_800EC2A0_player.stateFlags & 0xF0) != 0xE0)) {
            return 1;
        }
    }

    return 0;
}
