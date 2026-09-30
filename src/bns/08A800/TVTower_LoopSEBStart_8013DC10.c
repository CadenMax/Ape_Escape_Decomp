#include "ctx.h"

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 D_801442CC_loopSEB;

void TVTower_LoopSEBStart_8013DC10(s32 arg0) {
    D_801442CC_loopSEB = Sound_PlayLooped_800879B8(0, arg0);
}
