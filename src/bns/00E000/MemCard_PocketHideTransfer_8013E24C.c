#include "ctx.h"

extern s16 D_8013F2B4_notPocketStation;
extern void func_80021EE8(s32, s32*, s32*);
extern void func_801440B4(s32);
extern void McxSync_8014239C(s32, s32*, s32*);

s32 MemCard_PocketHideTransfer_8013E24C(void) {
    s32 sp10;
    s32 sp14;

    if (D_8013F2B4_notPocketStation != 0) {
        return 0;
    }
    func_80021EE8(0, &sp10, &sp14);
    func_801440B4(0);
    McxSync_8014239C(0, &sp10, &sp14);
    return 0;
}
