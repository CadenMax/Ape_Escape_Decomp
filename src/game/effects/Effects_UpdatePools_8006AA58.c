#include "ctx.h"

// Updates and draws those pools each frame (Effect_UpdateDebris_800713D0, Effect_UpdateRings_8006FF48, Effect_UpdateZigzags_80070DF4, DashHoop_UpdateRingGlow_8006DB58, Effect_UpdateGlows_8006EE9C, Effect_UpdateStreaks_8006E220, Effect_UpdateChunks_800705C0, Capture_UpdateEffects_8006C734, Effect_UpdatePuffs_8006D608, Player_UpdateEffects_8006B860). Called by Game_InGame_8005BF90 (on non-exit frames), GalaxyMonkey's Play / HowTo and the cutscene players (Cutscene_PlayScene, Cutscene_PlayInGame).
void Effects_UpdatePools_8006AA58(void) {
    Effect_UpdateDebris_800713D0();
    Effect_UpdateRings_8006FF48();
    Effect_UpdateZigzags_80070DF4();
    DashHoop_UpdateRingGlow_8006DB58();
    Effect_UpdateGlows_8006EE9C();
    Effect_UpdateStreaks_8006E220();
    Effect_UpdateChunks_800705C0();
    Capture_UpdateEffects_8006C734();
    Effect_UpdatePuffs_8006D608();
    Player_UpdateEffects_8006B860();
}
