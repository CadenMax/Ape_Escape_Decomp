#include "ctx.h"

extern s32 D_800B2210_groundQueryCount;

// Increments D_800B2210_groundQueryCount, which Collision_Update resets to 0 each frame; only caller Ground_FindFloor_8004D8E0.
s32 Ground_CountQuery_80071D80(void) {
    D_800B2210_groundQueryCount += 1;
    return 0;
}
