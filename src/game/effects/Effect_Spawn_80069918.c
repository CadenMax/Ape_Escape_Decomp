#include "ctx.h"

extern void Effect_SpawnFrom_8006974C(int a0, int a1, void *a2, void *a3);
extern int D_800B183C_effectScripts;
extern int D_800B1908_effectComposites;

// Spawns effect `a` at position `b` with the default script tables D_800B183C_effectScripts / D_800B1908_effectComposites (311 call sites in 172 files).
void Effect_Spawn_80069918(int a, int b) {
    Effect_SpawnFrom_8006974C(a, b, &D_800B183C_effectScripts, &D_800B1908_effectComposites);
}
