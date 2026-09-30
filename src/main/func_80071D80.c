#include "ctx.h"

extern s32 D_800B2210;

// Increments D_800B2210, which Collision_Update resets to 0 each frame; only caller the camera function func_8004D8E0.
s32 func_80071D80(void) {
    D_800B2210 += 1;
    return 0;
}
