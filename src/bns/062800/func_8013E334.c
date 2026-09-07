#include "ctx.h"

extern s32 func_8005830C(s32, s32);

s32 func_8013E334(s32 arg0) {
    if (func_8005830C(arg0, 0) == 6 || func_8005830C(arg0, 1) == 6) {
        return 1;
    }
    return 0;
}
