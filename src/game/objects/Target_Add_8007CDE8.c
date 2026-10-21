#include "ctx.h"

extern s32 D_800F52B0_targets[32];

s32 Target_Add_8007CDE8(void *target) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_800F52B0_targets[i] != 0) {
            continue;
        }

        D_800F52B0_targets[i] = (s32)target;
        return i;
    }

    return -1;
}
