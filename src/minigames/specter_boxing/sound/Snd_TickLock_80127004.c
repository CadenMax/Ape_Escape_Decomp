#include "ctx.h"

extern s32 D_80135B60_sndTickLock;

s32 Snd_TickLock_80127004(s32 lock) {
    if (lock < 2) {
        D_80135B60_sndTickLock = lock;
    }

    return D_80135B60_sndTickLock;
}
