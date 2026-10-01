#include "ctx.h"

extern void Effect_SpawnFrom_8006974C(int a0, void *a1, void *a2, void *a3);
extern s16 D_800B183C_effectScripts;
extern s16 D_800B1908_effectComposites;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16_80069944;

void Effect_SpawnXYZ_80069944(int a0, s16 a1, s16 a2, s16 a3) {
    Vec3s16_80069944 local;
    local.x = a1;
    local.y = a2;
    local.z = a3;
    Effect_SpawnFrom_8006974C(a0, &local, &D_800B183C_effectScripts, &D_800B1908_effectComposites);
}
