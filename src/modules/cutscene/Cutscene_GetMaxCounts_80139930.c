#include "ctx.h"

extern u32 D_8013C5DC_maxVertCount;
extern u32 D_8013C5E0_maxColourCount;

void Cutscene_GetMaxCounts_80139930(s32 *vertCount, s32 *colourCount) {
    *vertCount = D_8013C5DC_maxVertCount;
    *colourCount = D_8013C5E0_maxColourCount;
}
