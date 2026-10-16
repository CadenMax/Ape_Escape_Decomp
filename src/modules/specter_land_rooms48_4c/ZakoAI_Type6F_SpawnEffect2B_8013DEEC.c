#include "ctx.h"

void ZakoAI_Type6F_SpawnEffect2B_8013DEEC(s32 z, s32 count) {
    s32 n;

    n = count;
    if (n > 0) {
        do {
            Zako_SpawnEffect_80057524(z, 0x2B, 0, 0, 0);
            n -= 1;
        } while (n > 0);
    }
}
