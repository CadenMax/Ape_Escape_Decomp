#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern void PlayerAct_ClubSpinBoost_80066088(Player *arg0);

// Player action 31: targetDir = the right stick's world direction turned 90 degrees (-z, x), then action 38 (PlayerAct_ClubSpinBoost_80066088).
// Never reached in the retail game: its action number is in no transition, per-frame or state-script entry of any
// of the 10 animation sets (dumped from RAM, identical in 14 scenes) and nothing calls it, so what it looks like
// in game cannot be checked (2026-10-09-ingame-tests-round3/R0-verdicts.tsv).
void PlayerAct_ClubSpinTurn90Neg_80066658(void) {
    D_800EC2A0_player.targetDir.vy = 0;
    D_800EC2A0_player.targetDir.vx = -D_800E53E0_pad.rightWorld.vz;
    D_800EC2A0_player.targetDir.vz = D_800E53E0_pad.rightWorld.vx;
    // PlayerAct_ClubSpinBoost takes no argument; the &player passed here is ignored
    PlayerAct_ClubSpinBoost_80066088(&D_800EC2A0_player);
}
