#include "ctx.h"

extern void Effect_SpawnRingsStep_80070190(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

// Effect_SpawnRingsStep_80070190 with step 6: spawns n copies of a ring template. Composite effect command 0x32 (Effect_SpawnFrom) and the rest of its 152 call sites in 82 files.
void Effect_SpawnRings_800702E4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    Effect_SpawnRingsStep_80070190(a0, a1, a2, a3, 6, a4);
}
