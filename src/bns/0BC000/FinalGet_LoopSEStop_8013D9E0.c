#include "ctx.h"

extern s32 D_80142798_loopSE;
extern void Sound_StopSE_80088144();

// // The SE id argument is never loaded, so Sound_StopSE gets whatever is in a0.
void FinalGet_LoopSEStop_8013D9E0(void) {
    s32 unused;
    if (D_80142798_loopSE != -1) {
        Sound_StopSE_80088144(unused, D_80142798_loopSE);
    }
}
