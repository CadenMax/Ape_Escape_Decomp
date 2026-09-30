#include "ctx.h"

extern s16 D_800BCFBC_rumbleLarge[2];

void Ski_AddRumbleLarge_80123688(s32 idx, s16 val) {
    s16 *p = &D_800BCFBC_rumbleLarge[idx & 1];

    *p += val;
    if (*p >= 0x801) {
        *p = 0x7FF;
    }
}
