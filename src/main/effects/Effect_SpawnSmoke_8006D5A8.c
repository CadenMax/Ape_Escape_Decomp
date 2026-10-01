#include "ctx.h"

extern void Effect_AddSmoke_8006D520(s32 a0, s32 a1);

// Effect_AddSmoke_8006D520(arg, 0). Used by many stage modules.
void Effect_SpawnSmoke_8006D5A8(void) {
    s32 x;
    Effect_AddSmoke_8006D520(x, 0);
}
