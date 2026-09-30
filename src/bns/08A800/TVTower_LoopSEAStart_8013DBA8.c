#include "ctx.h"

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 D_801442C8_loopSEA;

void TVTower_LoopSEAStart_8013DBA8(s32 arg0) {
    D_801442C8_loopSEA = Sound_PlayLooped_800879B8(0, arg0);
}
