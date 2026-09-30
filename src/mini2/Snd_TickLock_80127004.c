#include "ctx.h"

extern s32 D_80135B60_sndTickLock;

s32 Snd_TickLock_80127004(s32 arg0) {
    if (arg0 < 2) {
        D_80135B60_sndTickLock = arg0;
    }
    return D_80135B60_sndTickLock;
}
