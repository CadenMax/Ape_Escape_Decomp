#include "ctx.h"

extern s16 D_8013F2B4_notPocketStation;
extern void MemCardSync(s32, s32*, s32*);
extern void func_801440B4(s32);
extern void McxSync_8014239C(s32, s32*, s32*);

// Callers pass a value (0, -1, -4, -7); it is not read.
s32 CardMenu_PocketHideTransfer_8013E24C(void) {
    s32 cmd;
    s32 result;

    if (D_8013F2B4_notPocketStation != 0) {
        return 0;
    }

    MemCardSync(0, &cmd, &result);
    func_801440B4(0);
    McxSync_8014239C(0, &cmd, &result);
    return 0;
}
