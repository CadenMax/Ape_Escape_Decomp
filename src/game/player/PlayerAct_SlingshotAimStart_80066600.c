#include "ctx.h"

// Never reached in the retail game: its action number is in no transition, per-frame or state-script entry of any
// of the 10 animation sets (dumped from RAM, identical in 14 scenes) and nothing calls it, so what it looks like
// in game cannot be checked (2026-10-09-ingame-tests-round3/R0-verdicts.tsv).
void PlayerAct_SlingshotAimStart_80066600(void) {
    Camera_StartSlingshotAim_8004B4D8();
}
