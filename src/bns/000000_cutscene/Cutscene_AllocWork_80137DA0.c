#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();
extern void Cutscene_GetMaxCounts_80139930(s32 *, s32 *);
extern u8 *D_8013C5B4_work;
extern u8 *D_8013C5B8;

void Cutscene_AllocWork_80137DA0(void) {
    s32 sp10;
    s32 sp14;
    u8 *work;

    Cutscene_GetMaxCounts_80139930(&sp10, &sp14);
    work = Mem_Smalloc_8008C17C((sp10 * 8) + (sp14 * 4));
    D_8013C5B4_work = work;
    D_8013C5B8 = work + (sp14 * 4);
}
