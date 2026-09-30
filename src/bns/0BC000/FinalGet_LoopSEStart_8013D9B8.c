#include "ctx.h"

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 D_80142798_loopSE;

void FinalGet_LoopSEStart_8013D9B8(s32 arg0) {
    D_80142798_loopSE = Sound_PlayLooped_800879B8(0, arg0);
}
