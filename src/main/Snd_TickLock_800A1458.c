#include "ctx.h"

extern s32 D_800B44E4;

s32 Snd_TickLock_800A1458(s32 arg0) {
    if (arg0 < 2) {
        D_800B44E4 = arg0;
    }
    return D_800B44E4;
}
