#include "ctx.h"

extern void Effect_AddPuff_8006D520(void *a0, int a1);

// Effect_AddPuff_8006D520(pos, 2). Only caller Player_UpdateHurtEffect_8006C394.
// pos is never set here: the caller's position pointer in a0 passes straight through.
void Effect_SpawnPuffSmall_8006D5E8(void) {
    void *pos;
    Effect_AddPuff_8006D520(pos, 2);
}
