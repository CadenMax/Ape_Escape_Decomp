#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();
extern void Cutscene_GetMaxCounts_80139930(s32 *, s32 *);
extern u8 *D_8013C5B4_work;
extern u8 *D_8013C5B8_workVerts;

void Cutscene_AllocWork_80137DA0(void) {
    s32 vertCount;
    s32 colourCount;
    u8 *work;

    Cutscene_GetMaxCounts_80139930(&vertCount, &colourCount);
    work = Mem_Smalloc_8008C17C((vertCount * 8) + (colourCount * 4));
    D_8013C5B4_work = work;
    D_8013C5B8_workVerts = work + (colourCount * 4);
}
