#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

void SetTexWindow_801095F8(DR_TWIN *p, RECT *tw) {
    setlen(p, 2);
    p->code[0] = LibGpu_get_tw_80109D68(tw);
    p->code[1] = 0;
}
