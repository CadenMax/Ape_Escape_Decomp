#include "ctx.h"

extern s32 D_801442C8;
extern void Sound_StopSE_80088144(s32 arg0, s32 arg1);

void TVTower_LoopSEAStop_8013DBD0(s32 arg0) {
    if (D_801442C8 != -1) {
        Sound_StopSE_80088144(arg0, D_801442C8);
    }
}
