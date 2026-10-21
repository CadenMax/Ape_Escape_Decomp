#include "ctx.h"

extern s32 D_800DFE00_bestTimes[];
extern s32 D_800DFE60_specterLandBestTime;

s32 Save_BestTime_80096694(s32 level) {
    if ((u32)(level - 0x18) < 6U) {
        return D_800DFE60_specterLandBestTime;
    }

    return D_800DFE00_bestTimes[level];
}
