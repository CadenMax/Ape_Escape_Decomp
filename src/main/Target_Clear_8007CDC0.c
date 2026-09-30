#include "ctx.h"

extern s32 D_800F52B0_targets[];

void Target_Clear_8007CDC0(void) {
    s32 *p;
    s32 i;
    char *base;

    i = 0x1F;
    base = (char *)D_800F52B0_targets;
    p = (s32 *)(base + 0x7C);
    do {
        *p = 0;
        i -= 1;
        p--;
    } while (i >= 0);
}
