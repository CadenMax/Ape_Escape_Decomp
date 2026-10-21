#include "ctx.h"

extern s32 D_800B44E4_sndTickLock;

s32 Snd_TickLock_800A1458(s32 lock) {
    if (lock < 2) {
        D_800B44E4_sndTickLock = lock;
    }

    return D_800B44E4_sndTickLock;
}
