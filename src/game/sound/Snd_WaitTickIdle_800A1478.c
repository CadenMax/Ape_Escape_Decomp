#include "ctx.h"

extern s32 Snd_TickLock_800A1458(s32);

s32 Snd_WaitTickIdle_800A1478(void) {
    u32 i;

    i = 0;

    while (Snd_TickLock_800A1458(2) != 0) {
        if (i > 0x89CFFU) {
            return 1;
        }

        i++;
    }

    return 0;
}
