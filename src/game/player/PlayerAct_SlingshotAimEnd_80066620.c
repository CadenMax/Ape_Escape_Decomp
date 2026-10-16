#include "ctx.h"

// Never reached in the retail game: its action number is in no transition, per-frame or state-script entry of any
// of the 10 animation sets (dumped from RAM, identical in 14 scenes) and nothing calls it, so what it looks like
// in game cannot be checked (wq3-2026-10-09/R0-verdicts.tsv).
void PlayerAct_SlingshotAimEnd_80066620(void) {
    Camera_EndSlingshotAim_8004B530();
}
