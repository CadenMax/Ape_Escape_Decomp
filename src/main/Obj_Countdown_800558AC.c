#include "ctx.h"

typedef struct {
    u8 pad0[0xC9];
    u8 unkC9;
} Actor;

// Per-object countdown at +0xC9: `arg1` >= 0 sets it (returns 0); a negative
// `arg1` ticks it down and returns 1 while it is still running.
s32 Obj_Countdown_800558AC(Actor *arg0, s32 arg1) {
    if (arg1 < 0) {
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
            return 1;
        }
        return 0;
    }
    arg0->unkC9 = arg1;
    return 0;
}
