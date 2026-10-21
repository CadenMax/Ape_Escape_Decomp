#include "ctx.h"

extern s32 D_80140194_sndTickLock;

s32 Snd_TickLock_80132B24(s32 lock) {
    if (lock < 2) {
        D_80140194_sndTickLock = lock;
    }

    return D_80140194_sndTickLock;
}
