#include "ctx.h"

s32 func_80086FD8(s32 arg0, s32 arg1) {
    if (arg0 == 0x4B || (arg0 == 0x48 && arg1 == 0x4C) ||
        arg0 == 0x4 || (arg0 == 0x3 && arg1 == 0x4) ||
        arg0 == 0x22 || (arg0 == 0x21 && arg1 == 0x22) ||
        (arg0 == 0x20 && arg1 == 0x1E) || (arg0 == 0x1E && arg1 == 0x20) ||
        (arg0 == 0x8 && arg1 == 0x6) || (arg0 == 0x6 && arg1 == 0x8) ||
        (arg0 == 0x9 && arg1 == 0xA) || (arg0 == 0xA && arg1 == 0x9)) {
        return 1;
    }
    return 0;
}
