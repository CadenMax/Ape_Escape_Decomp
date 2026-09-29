#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();
extern void func_80139930(s32 *, s32 *);
extern u8 *D_8013C5B4;
extern u8 *D_8013C5B8;

void func_80137DA0(void) {
    s32 sp10;
    s32 sp14;
    u8 *temp;

    func_80139930(&sp10, &sp14);
    temp = Mem_Smalloc_8008C17C((sp10 * 8) + (sp14 * 4));
    D_8013C5B4 = temp;
    D_8013C5B8 = temp + (sp14 * 4);
}
