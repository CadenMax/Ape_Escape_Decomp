#include "ctx.h"
#include "player.h"

extern int (*D_800B03DC_playerCond25)(void);
extern s32 D_800EC0DC_jump2;
extern Player D_800EC2A0_player;

// Player action 2 (jump take-off -> airborne): adds jump2 to the vertical
// velocity if condition 25 (D_800B03DC_playerCond25 = PlayerCond_JumpHeld: R1/R2 still held)
// holds, so holding jump gives a higher jump.
void PlayerAct_JumpBoost_80065D7C(void) {
    if (D_800B03DC_playerCond25() != 0) {
        D_800EC2A0_player.velY += D_800EC0DC_jump2 << 7;
    }
}
