#include "ctx.h"
#include "cutscene.h"

extern CutRect D_8013C820_savedVramRects[];

CutRect *Cutscene_GetVramRect_8013BC04(s32 idx) {
    return &D_8013C820_savedVramRects[idx];
}
