#include "ctx.h"

extern s16 D_800E00D0_entryClearStatus;

// Returns D_800E00D0_entryClearStatus, the level's clear status (Game.clearStatus) saved when Level_EnterRoom loaded it.
s16 Level_EntryClearStatus_80097748(void) {
    return D_800E00D0_entryClearStatus;
}
