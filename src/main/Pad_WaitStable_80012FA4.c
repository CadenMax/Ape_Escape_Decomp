#include "ctx.h"

extern s32 func_8002B54C(s32);

s32 Pad_WaitStable_80012FA4(void) {
    s32 v;

    v = func_8002B54C(0);
    while (v != 6) {
        if (v == 0) {
            return -1;
        }
        if (v == 2) {
            return -1;
        }
        v = func_8002B54C(0);
    }
    return 0;
}
