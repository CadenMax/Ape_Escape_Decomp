#include "ctx.h"

extern s32 Snd_TickLock_80132B24(s32 arg0);

s32 Snd_WaitTickIdle_80132B44(s16 unused) {
    u32 i;

    i = 0;

    while (Snd_TickLock_80132B24(2) != 0) {
        if (i > 0x89CFFU) {
            return 1;
        }

        i++;
    }

    return 0;
}
