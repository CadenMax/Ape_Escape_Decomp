#include "ctx.h"

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 D_80142728_loopSE;

void SpecterLand_Room46Boss_LoopSEStart_8013DF38(s32 se) {
    D_80142728_loopSE = Sound_PlayLooped_800879B8(0, se);
}
