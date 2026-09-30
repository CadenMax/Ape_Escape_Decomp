#include "ctx.h"

extern s32 D_800BF378_itemsCollected[];

void Items_ClearCollected_80084894(void) {
    s8 *base;
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 7;
    base = (s8 *) D_800BF378_itemsCollected;
    var_v0 = (s32 *) (base + 0x1C);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
}
