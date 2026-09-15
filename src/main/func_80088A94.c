#include "ctx.h"

s32 func_80088A94(s16 arg0, s16 arg1) {
    if (arg0 < 0) {
        if (arg1 < 0) {
            return 1;
        }
        return 0x1000;
    }
    if (arg1 < 0) {
        return 0x10;
    }
    return 0x100;
}
