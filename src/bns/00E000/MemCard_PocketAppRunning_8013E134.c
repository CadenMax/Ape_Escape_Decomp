#include "ctx.h"

extern s16 D_8013F2B4_notPocketStation;
extern void func_80021EE8(s32, s32 *, s32 *);
extern void func_8014467C(s32, s16 *);
extern void McxSync_8014239C(s32, s32 *, s32 *);

s32 MemCard_PocketAppRunning_8013E134(void) {
    s16 sp10[16];
    s32 sp30;
    s32 sp34;
    s32 ret;

    if (D_8013F2B4_notPocketStation == 0) {
        func_80021EE8(0, &sp30, &sp34);
        func_8014467C(0, sp10);
        McxSync_8014239C(0, &sp30, &sp34);
        ret = sp10[0];
    } else {
        ret = 0;
    }
    return ret;
}
