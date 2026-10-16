#include "ctx.h"

// Resets the effect pools (Effect_ClearDebris_80071158, Effect_ClearRings_8006FEB4, Effect_ClearZigzags_80070BA8, DashHoop_ClearRingGlow_8006DB28, Effect_ClearGlows_8006EDAC, Effect_ClearStreaks_8006E08C). Called by Effects_Init_80069560 and GalaxyMonkey (Main and ResetRound).
void Effects_ClearPools_8006AA10(void) {
    Effect_ClearDebris_80071158();
    Effect_ClearRings_8006FEB4();
    Effect_ClearZigzags_80070BA8();
    DashHoop_ClearRingGlow_8006DB28();
    Effect_ClearGlows_8006EDAC();
    Effect_ClearStreaks_8006E08C();
}
