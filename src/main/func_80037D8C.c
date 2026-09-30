#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

s32 func_80037D8C(void) {
    s32 value = D_800B4DC8_curMonkey->targetDist;

    if (value < 800)
        return 50;
    if (value > 2000)
        return 0;
    return (((2000 - value) / 24) << 12) / 360;
}
