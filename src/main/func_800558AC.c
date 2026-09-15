#include "ctx.h"

typedef struct {
    u8 pad0[0xC9];
    u8 unkC9;
} Actor;

s32 func_800558AC(Actor *arg0, s32 arg1) {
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
