#include "ctx.h"
#include "zakoshots.h"

extern ZakoType6BPuff D_80144A28_type6BPuffs[];

s32 ZakoAI_Type6B_FindFreePuff_8013EF20(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_80144A28_type6BPuffs[i].life == 0) {
            return i;
        }
    }

    return -1;
}
