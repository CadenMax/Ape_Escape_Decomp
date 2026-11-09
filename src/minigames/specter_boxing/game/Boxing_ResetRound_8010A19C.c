// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80146380_boxers
#define DECLARES_D_80135D84_anims
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// Declared as `Boxer D_80146380_boxers[2]` (boxing.h declares `Boxer D_80146380_boxers[]`): the shipped code in this
// file needs it.
extern Boxer D_80146380_boxers[2];

// Declared as `s32 *D_80135D84_anims` (boxing.h declares `u8 *D_80135D84_anims`): the shipped code in this file needs
// it.
extern s32 *D_80135D84_anims;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135DB8_getUpInputLock = 0;
s16 D_80135DC4_scoreBalance = 0;

void Boxing_ResetRound_8010A19C(void) {
    Boxer *e = D_80146380_boxers;

    Boxing_ResetBoxerState_80104DC8(e, 0);
    Boxing_ResetCpuTimer_80113174(e, 0);
    e++;
    Boxing_ResetBoxerState_80104DC8(e, 1);
    Boxing_ResetCpuTimer_80113174(e, 0);
    D_80135D2E_downCount = 0;
    D_80135D2C_downTimer = 0;
    D_80135DB8_getUpInputLock = 0;
    D_80135DC4_scoreBalance = 0;
}

// Empty; no caller in MINI2.
void Unused_EmptyStub_8010A204(void) {
}

void Boxing_ResetBoxerAnim_8010A20C(Boxer *e) {
    e->downTimer = 0;
    e->anim = (u8 *)D_80135D84_anims + *D_80135D84_anims;
    e->animFrame = 0;
    e->altBone2Index = 0;
}
