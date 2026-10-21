#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern s16 D_800E78A0_zakoCount;

Zako *Zako_FindFreeSlot_80050CD0(void) {
    s32 i;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        if (((D_800E6A20_zako[i].flags.w >> 4) & 1) == 0) {
            return &D_800E6A20_zako[i];
        }
    }

    return (Zako *)0;
}
