#include "ctx.h"

extern s32 D_801442CC_loopSEB;
extern void Sound_StopSE_80088144(s32, s32);

void TVTower_LoopSEBStop_8013DC38(s32 sound) {
    if (D_801442CC_loopSEB != -1) {
        Sound_StopSE_80088144(sound, D_801442CC_loopSEB);
    }
}
