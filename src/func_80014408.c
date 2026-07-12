#include "ctx.h"

/* Depth-cue color lighting: IR1-3 = vector, RGBC = color, IR0 = depth factor,
   result RGB2 stored to a3. Stock gte_dpcl() pads two nops; the original has
   one, hence the bare-opcode variant with an explicit nop. */
void func_80014408(void *a0, void *a1, int a2, void *a3)
{
    gte_ldlvl(a0);
    gte_ldrgb(a1);
    gte_lddp(a2);
    __asm__ volatile ("nop");
    gte_dpcl_b();
    gte_strgb(a3);
}
