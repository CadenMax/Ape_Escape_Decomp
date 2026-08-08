#include "ctx.h"

extern s32 func_8005BBB8(s32);

s32 func_80078868(s16 arg0, s16 arg1) {
    s32 ret;

    if (arg0 == 3 || (ret = func_8005BBB8(arg1)) < 0 || ret == 0x80 ||
        ret == 0x82 || ret == 0x81) {
        return 0x29;
    }
    return ret;
}
