#include "ctx.h"

extern s32 D_80140194_sndTickLock;

s32 Snd_TickLock_80132B24(s32 arg0) {
    if (arg0 < 2) {
        D_80140194_sndTickLock = arg0;
    }
    return D_80140194_sndTickLock;
}
