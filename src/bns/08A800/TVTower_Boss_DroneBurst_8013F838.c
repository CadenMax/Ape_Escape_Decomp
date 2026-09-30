#include "ctx.h"

extern void TVTower_SpawnSmoke8_8013DE24(s32 arg0);
extern void Effect_Spawn_80069918(s32 a, s32 b);
extern void Effect_SpawnFrom_8006974C(s32 a, s32 b, void *c, s32 d);
extern void Effect_SpawnGlow_8006EDD8(s32 a, s32 b, s32 c, s32 d);
extern void Effect_SpawnRings_800702E4(s32 a, void *b, s32 c, s32 d, s32 e);
extern u8 D_80143718_fxScripts[];
extern u8 D_801438A4_droneBurstRing[];

void TVTower_Boss_DroneBurst_8013F838(s32 arg0) {
    TVTower_SpawnSmoke8_8013DE24(arg0);
    TVTower_SpawnSmoke8_8013DE24(arg0);
    Effect_Spawn_80069918(0x112, arg0);
    Effect_SpawnFrom_8006974C(0xD4, arg0, D_80143718_fxScripts, 0);
    Effect_SpawnGlow_8006EDD8(arg0, 1, 0x200, 0);
    Effect_SpawnRings_800702E4(arg0, D_801438A4_droneBurstRing, 1, 0, 0);
}
