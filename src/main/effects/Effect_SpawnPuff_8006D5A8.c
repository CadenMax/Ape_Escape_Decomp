#include "ctx.h"

extern void Effect_AddPuff_8006D520(s32 a0, s32 a1);

// Effect_AddPuff_8006D520(pos, 0). Used by many stage modules.
// pos is never set here: the caller's position pointer in a0 passes straight through.
void Effect_SpawnPuff_8006D5A8(void) {
    s32 pos;
    Effect_AddPuff_8006D520(pos, 0);
}
