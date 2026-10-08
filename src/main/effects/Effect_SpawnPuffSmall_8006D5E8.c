#include "ctx.h"

extern void Effect_AddPuff_8006D520(void *a0, int a1);

// Effect_AddPuff_8006D520(arg, 2). Called by Player_UpdateHurtEffect_8006C394.
void Effect_SpawnPuffSmall_8006D5E8(void) {
    void *a0;
    Effect_AddPuff_8006D520(a0, 2);
}
