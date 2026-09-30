#include "ctx.h"

extern void TVTower_AddSparks_80142080(s32 arg0, s32 arg1);
extern void Effect_SpawnRings_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern u8 D_800B1D5C[];

void TVTower_TankShellImpact_8014263C(s32 arg0, s32 arg1) {
    TVTower_AddSparks_80142080(arg0, 0x20);
    Effect_SpawnRings_800702E4(arg0, &D_800B1D5C[0], 1, 0, arg1);
    Effect_SpawnRings_800702E4(arg0, &D_800B1D5C[0x2A0], 1, 0, arg1);
}
