#include "ctx.h"
#include "player.h"

extern struct {
    u8 pad0[0x19C];
    u16 unk19C;
    u16 pad1;
    u16 unk1A0;
} D_800E53E0_pad;

extern Player D_800EC2A0_player;

extern void PlayerAct_ClubSpinBoost_80066088(u32 arg0);

// Player action 32: targetDir = the right stick's world direction turned 90 degrees the other way (z, -x), then action 38.
// Never reached in the retail game: its action number is in no transition, per-frame or state-script entry of any
// of the 10 animation sets (dumped from RAM, identical in 14 scenes) and nothing calls it, so what it looks like
// in game cannot be checked (2026-10-09-ingame-tests-round3/R0-verdicts.tsv).
void PlayerAct_ClubSpinTurn90Pos_8006669C(void) {
    u32 t;
    D_800EC2A0_player.targetDir.vy = 0;
    t = D_800E53E0_pad.unk1A0;
    D_800EC2A0_player.targetDir.vx = D_800E53E0_pad.unk1A0;
    D_800EC2A0_player.targetDir.vz = -(s16) D_800E53E0_pad.unk19C;
    // PlayerAct_ClubSpinBoost takes no argument; t passed here is ignored
    PlayerAct_ClubSpinBoost_80066088(t);
}
