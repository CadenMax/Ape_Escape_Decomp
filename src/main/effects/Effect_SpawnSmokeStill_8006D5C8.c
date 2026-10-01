#include "ctx.h"

extern void Effect_AddSmoke_8006D520(int a0, int a1);

// Effect_AddSmoke_8006D520(arg, 1). Used by stage modules.
void Effect_SpawnSmokeStill_8006D5C8(int a0) {
    Effect_AddSmoke_8006D520(a0, 1);
}
