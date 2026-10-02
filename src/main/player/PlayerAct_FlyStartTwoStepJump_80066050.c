#include "ctx.h"
#include "player.h"

extern KakeruParams D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;

// Like PlayerAct_FlyStartJump_80066028 but with tobnp; the propeller list runs it from state 0x36, the
// 2-step jump's airborne state.
void PlayerAct_FlyStartTwoStepJump_80066050(void) {
    D_800EC2A0_player.flyWarpTimer = D_800EC0D0_kakeruParams.flyT;
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.tobnp << 5;
}
