#include "ctx.h"

extern void func_80021EE8(s32, s32*, s32*);
extern void func_80144504(s32);
extern void McxSync_8014239C(s32, s32*, s32*);
extern s16 D_8013F2B4_notPocketStation;

s32 MemCard_PocketCheckType_8013E0B8(void) {
    s32 sp10;
    s32 sp14;

    func_80021EE8(0, &sp10, &sp14);
    func_80144504(0);
    McxSync_8014239C(0, &sp10, &sp14);
    if (sp14 == 0) {
        D_8013F2B4_notPocketStation = 0;
    } else {
        D_8013F2B4_notPocketStation = 1;
    }
    return 0;
}
