#include "ctx.h"

extern void SpecterFactory_AddSparks_8013FC70(void *, int);
extern void Effect_SpawnRings_800702E4(void *, void *, int, int, void *);
extern u8 D_800B1D5C[];

void SpecterFactory_TankShellImpact_8014022C(void *arg0, void *arg1) {
    SpecterFactory_AddSparks_8013FC70(arg0, 0x20);
    Effect_SpawnRings_800702E4(arg0, &D_800B1D5C[0], 1, 0, arg1);
    Effect_SpawnRings_800702E4(arg0, &D_800B1D5C[0x2A0], 1, 0, arg1);
}
