#include "ctx.h"

extern void Effect_SpawnFrom_8006974C(int a0, int a1, void *a2, void *a3);
extern int D_800B183C_effectScripts;
extern int D_800B1908_effectComposites;

// Spawns effect `a` at position `b` (172 callers), with the default script tables.
void Effect_Spawn_80069918(int a, int b) {
    Effect_SpawnFrom_8006974C(a, b, &D_800B183C_effectScripts, &D_800B1908_effectComposites);
}
