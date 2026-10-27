// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801404F0_rumbleSmall
#include "ctx.h"
#include "ski.h"

// Declared as `s16 D_801404F0_rumbleSmall[2]` (ski.h declares `s16 D_801404F0_rumbleSmall`): the shipped code in this
// file needs it.
extern s16 D_801404F0_rumbleSmall[2];

void Ski_AddRumbleSmall_801236C8(s32 idx, s16 val) {
    idx &= 1;
    D_801404F0_rumbleSmall[idx] += val;
    if (D_801404F0_rumbleSmall[idx] >= 0x801) {
        D_801404F4_rumbleLarge[idx] = 0x7FF; // overflow sets the large motor; rumbleSmall itself is never clamped
    }
}
