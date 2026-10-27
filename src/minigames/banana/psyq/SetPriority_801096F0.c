#include "ctx.h"
#include "libgpu.h"

void SetPriority_801096F0(DR_STP *p, s32 sfb, s32 mask) {
    setlen(p, 2);
    p->code[0] = (sfb ? 0xE6000002 : 0xE6000000) | (mask != 0);
    p->code[1] = 0;
}
