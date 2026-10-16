#include "ctx.h"

extern s32 D_801442C8_loopSEA;
extern void Sound_StopSE_80088144(s32 arg0, s32 arg1);

void TVTower_LoopSEAStop_8013DBD0(s32 sound) {
    if (D_801442C8_loopSEA != -1) {
        Sound_StopSE_80088144(sound, D_801442C8_loopSEA);
    }
}
