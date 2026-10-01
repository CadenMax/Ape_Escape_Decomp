#include "ctx.h"

extern u32 D_8013C5DC_maxVertCount;
extern u32 D_8013C5E0_maxColourCount;

void Cutscene_GetMaxCounts_80139930(s32 *arg0, s32 *arg1) {
    *arg0 = D_8013C5DC_maxVertCount;
    *arg1 = D_8013C5E0_maxColourCount;
}
