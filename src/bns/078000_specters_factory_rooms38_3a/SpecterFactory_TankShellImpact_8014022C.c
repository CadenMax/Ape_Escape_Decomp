#include "ctx.h"

extern void SpecterFactory_AddShards_8013FC70(void *, int);
extern void Effect_SpawnRings_800702E4(void *, void *, int, int, void *);
extern u8 D_800B1D5C_ringTemplate2[];

void SpecterFactory_TankShellImpact_8014022C(void *pos, void *arg1) {
    SpecterFactory_AddShards_8013FC70(pos, 0x20);
    Effect_SpawnRings_800702E4(pos, &D_800B1D5C_ringTemplate2[0], 1, 0, arg1);
    Effect_SpawnRings_800702E4(pos, &D_800B1D5C_ringTemplate2[0x2A0], 1, 0, arg1);
}
