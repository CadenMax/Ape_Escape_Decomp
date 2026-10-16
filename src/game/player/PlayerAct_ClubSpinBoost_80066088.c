#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern s32 PlayerCond_RightSpinning_80065138(void);

// Player action 38: while the right stick spins (cond 5) and D_800F51E0_gadgets+0x28 < 8192, adds |rightSpin| to +0x2A and sets +0x2C = -64.
// Never reached in the retail game: its action number is in no transition, per-frame or state-script entry of any
// of the 10 animation sets (dumped from RAM, identical in 14 scenes) and its only callers, actions 31/32, are unreferenced too, so what it looks like
// in game cannot be checked (2026-10-09-ingame-tests-round3/R0-verdicts.tsv).
void PlayerAct_ClubSpinBoost_80066088(void) {
    if (PlayerCond_RightSpinning_80065138() && D_800F51E0_gadgets.u.stunClub.stretch < 8192) {
        s16 value = *(s16 *)0x1F800078;

        D_800F51E0_gadgets.u.stunClub.accel = -64;
        D_800F51E0_gadgets.u.stunClub.stretchSpeed += __builtin_abs(value);
    }
}
