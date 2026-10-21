#include "ctx.h"

extern s32 D_800F52B0_targets[32];

void Target_Remove_8007CE24(s32 target) {
    s32 *p;
    s32 i;

    i = 0;
    p = D_800F52B0_targets;
    do {
        if (*p == target) {
            *p = 0;
        }

        i++;
        p++;
    } while (i < 32);
}
