#include "ctx.h"

extern s32 D_80142798_loopSE;
extern void Sound_StopSE_80088144();

// Takes the SE id (BossUpdate passes 0xAE / 0xAF / 0xB0) though declared (void): it stays in a0 and
// becomes Sound_StopSE's first argument, so the call stops that SE.
void FinalGet_LoopSEStop_8013D9E0(void) {
    s32 se;

    if (D_80142798_loopSE != -1) {
        Sound_StopSE_80088144(se, D_80142798_loopSE);
    }
}
