#include "ctx.h"

s32 func_800505A0(s32 arg0) {
    if (arg0 == 0x61 || arg0 == 0x63 || arg0 == 0x6D || arg0 == 0x6E || arg0 == 0x84 ||
        (u32)(arg0 - 0x72) < 0x44) {
        return 1;
    }
    return 0;
}
