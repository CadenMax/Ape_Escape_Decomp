#include "ctx.h"

extern s32 D_800BF378_itemsCollected[];

void Items_ClearCollected_80084894(void) {
    s8 *base;
    s32 *p;
    s32 i;

    i = 7;
    base = (s8 *) D_800BF378_itemsCollected;
    p = (s32 *) (base + 0x1C);
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
