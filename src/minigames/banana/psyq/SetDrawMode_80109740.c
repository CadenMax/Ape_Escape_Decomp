#include "ctx.h"
#include "libgpu.h"

extern u8 D_801164B4_gpuDispEnv[];
extern void func_8010B510(void *, void *, s32);
extern u32 LibGpu_get_tw_80109D68(RECT *);
extern u32 LibGpu_get_cs_80109C1C(s16 x, s16 y);
extern u32 LibGpu_get_ce_80109CB4(s16 x, s16 y);
extern u32 LibGpu_get_ofs_80109D4C(u32 x, u32 y);
extern u32 LibGpu_get_mode_80109BFC(s32 dfe, s32 dtd, s32 tpage);


void SetDrawMode_80109740(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = LibGpu_get_mode_80109BFC(dfe, dtd, tpage & 0xFFFF);
    p->code[1] = LibGpu_get_tw_80109D68(tw);
}
