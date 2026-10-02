#include "ctx.h"
#include "player.h"

extern KakeruParams D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;

// Starts flying: resets the fly counter (+0x100) and sets vertical velocity
// from tobjp.
void PlayerAct_FlyStartJump_80066028(void) {
    D_800EC2A0_player.flyWarpTimer = D_800EC0D0_kakeruParams.flyT;
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.tobjp << 5;
}
