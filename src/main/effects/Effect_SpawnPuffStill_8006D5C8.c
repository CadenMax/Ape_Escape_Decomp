#include "ctx.h"

extern void Effect_AddPuff_8006D520(int a0, int a1);

// Effect_AddPuff_8006D520(arg, 1). Used by stage modules.
void Effect_SpawnPuffStill_8006D5C8(int a0) {
    Effect_AddPuff_8006D520(a0, 1);
}
