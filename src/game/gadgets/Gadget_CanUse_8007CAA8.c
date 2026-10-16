#include "ctx.h"
#include "game.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

s32 Gadget_CanUse_8007CAA8(s32 arg0) {
    u16 state;

    if (D_800EC2A0_player.cookies <= 0) {
        return 0;
    }
    if (D_800EC410_game.playerMode == 5) {
        return 0;
    }
    if (D_800EC410_game.playerMode == 6) {
        return 0;
    }
    if (D_800EC410_game.inputLock == 0xB) {
        return 0;
    }
    state = D_800EC2A0_player.state;
    if ((u32) (state - 0xE) < 2U) {
        return 0;
    }
    if ((u32) (state - 0x2F) < 2U) {
        return 0;
    }
    if ((u32) (state - 0x42) < 2U) {
        return 0;
    }
    return ((u32) (state - 0x1B) < 7U) ^ 1;
}
