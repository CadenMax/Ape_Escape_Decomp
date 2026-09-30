#include "ctx.h"

extern s32 D_800BF040;

// // Sets D_800BF040; Pause_Run passes 1 when the pause opens. No C code reads D_800BF040.
void func_80082310(s32 arg0) {
    D_800BF040 = arg0;
}
