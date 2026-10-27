#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

void SetDrawArea_80109630(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = LibGpu_get_cs_80109C1C(r->x, r->y);
    p->code[1] = LibGpu_get_ce_80109CB4((r->x + r->w - 1), (r->y + r->h - 1));
}
