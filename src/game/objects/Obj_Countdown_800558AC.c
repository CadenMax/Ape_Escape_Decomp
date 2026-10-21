#include "ctx.h"
#include "zako.h"

// Per-object countdown at +0xC9: `count` >= 0 sets it (returns 0); a negative
// `count` ticks it down and returns 1 while it is still running.
s32 Obj_Countdown_800558AC(Zako *z, s32 count) {
    if (count < 0) {
        if (z->countdown != 0) {
            z->countdown--;
            return 1;
        }

        return 0;
    }

    z->countdown = count;
    return 0;
}
