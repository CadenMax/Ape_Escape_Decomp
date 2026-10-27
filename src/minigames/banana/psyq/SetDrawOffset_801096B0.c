#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

void SetDrawOffset_801096B0(DR_OFFSET *p, s16 *ofs) {
    setlen(p, 2);
    p->code[0] = LibGpu_get_ofs_80109D4C(ofs[0], ofs[1]);
    p->code[1] = 0;
}
