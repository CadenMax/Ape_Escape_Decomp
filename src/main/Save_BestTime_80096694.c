#include "ctx.h"

extern s32 D_800DFE00_bestTimes[];
extern s32 D_800DFE60;

s32 Save_BestTime_80096694(s32 arg0) {
    if ((u32)(arg0 - 0x18) < 6U) {
        return D_800DFE60;
    }
    return D_800DFE00_bestTimes[arg0];
}
