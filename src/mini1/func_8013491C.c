#include "ctx.h"

extern s32 func_80132B44(void);
extern s32 func_80130114(s32 arg0, s32 arg1, s32 arg2);

s32 func_8013491C(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;

    if (func_80132B44() == 0) {
        ret = (s16)func_80130114(arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF);
    } else {
        ret = -1;
    }
    return ret;
}
