#include "ctx.h"
#include "boxer.h"

extern Boxer D_80146380_boxers[2];
extern s32 *D_80135D84_anims;
extern s16 D_80135D2E_downCount;
extern s16 D_80135D2C_downTimer;
extern s16 D_80135DB8_getUpInputLock;
extern s16 D_80135DC4_scoreBalance;
extern void Boxing_ResetBoxerState_80104DC8(Boxer *, s32);
extern void Boxing_ResetCpuTimer_80113174(Boxer *, s32);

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
    e->altHeadIndex = 0;
}
