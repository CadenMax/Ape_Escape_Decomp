#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0;

s32 func_8013D770(void) {
    if ((D_800E53E0.rightTravel >= 0x641) || (D_800E53E0.leftTravel >= 0x641)) {
        return 1;
    }
    return 0;
}
