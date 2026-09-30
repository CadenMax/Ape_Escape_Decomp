#include "ctx.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

extern u8 D_800B4E48_playerBodyPoint[];
extern u8 D_800B1D08[];
extern u8 D_800EC300_playerDir[];

// // Ring D_800B1D08 and effect 0x116 at Spike's body point D_800B4E48_playerBodyPoint. Only caller Player_SetPush (state 6, pushed).
void Player_PushEffect_8006CEFC(s32 a0, s32 a1, s32 a2) {
    Effect_SpawnRings_800702E4(D_800B4E48_playerBodyPoint, D_800B1D08, 1, 0, D_800EC300_playerDir);
    Effect_Spawn_80069918(0x116, D_800B4E48_playerBodyPoint);
}
