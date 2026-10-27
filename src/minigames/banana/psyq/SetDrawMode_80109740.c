#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

void SetDrawMode_80109740(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = LibGpu_get_mode_80109BFC(dfe, dtd, tpage & 0xFFFF);
    p->code[1] = LibGpu_get_tw_80109D68(tw);
}
