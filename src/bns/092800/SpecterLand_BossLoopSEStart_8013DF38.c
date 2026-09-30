#include "ctx.h"

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 D_80142728;

void SpecterLand_BossLoopSEStart_8013DF38(s32 arg0) {
    D_80142728 = Sound_PlayLooped_800879B8(0, arg0);
}
