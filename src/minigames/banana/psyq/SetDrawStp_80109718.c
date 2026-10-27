#include "ctx.h"
#include "libgpu.h"

void SetDrawStp_80109718(DR_STP *p, s32 pbw) {
    setlen(p, 2);
    p->code[0] = pbw ? 0xE6000001 : 0xE6000000;
    p->code[1] = 0;
}
