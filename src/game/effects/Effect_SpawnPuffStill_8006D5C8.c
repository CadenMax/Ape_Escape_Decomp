#include "ctx.h"

extern void Effect_AddPuff_8006D520(int a0, int a1);

// Effect_AddPuff_8006D520(arg, 1). Callers: the zako type 0x0D shot in four stage modules and zako type 0x6B's puffs (Specter Land rooms 4E-55).
void Effect_SpawnPuffStill_8006D5C8(int a0) {
    Effect_AddPuff_8006D520(a0, 1);
}
