#include "ctx.h"

extern s16 D_8013F2B4_notPocketStation;
extern void func_80021EE8(s32, s32 *, s32 *);
extern void func_8014467C(s32, s16 *);
extern void McxSync_8014239C(s32, s32 *, s32 *);

s32 MemCard_PocketAppRunning_8013E134(void) {
    s16 status[16];
    s32 cmd;
    s32 result;
    s32 ret;

    if (D_8013F2B4_notPocketStation == 0) {
        func_80021EE8(0, &cmd, &result);
        func_8014467C(0, status);
        McxSync_8014239C(0, &cmd, &result);
        ret = status[0];
    } else {
        ret = 0;
    }
    return ret;
}
