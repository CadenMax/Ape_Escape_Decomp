#include "ctx.h"

extern s16 D_800BCFB8_rumbleSmall[2];
extern s16 D_800BCFBC_rumbleLarge[2];

void Ski_AddRumbleSmall_801236C8(s32 idx, s16 val) {
    idx &= 1;
    D_800BCFB8_rumbleSmall[idx] += val;
    if (D_800BCFB8_rumbleSmall[idx] >= 0x801) {
        D_800BCFBC_rumbleLarge[idx] = 0x7FF;
    }
}
