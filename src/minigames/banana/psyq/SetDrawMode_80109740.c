#include "ctx.h"
#include "libgpu.h"

typedef struct {
    u8 addr[3];
    u8 len;
    u32 code[2];
} DR_X;

extern u8 D_801164B4_gpuDispEnv[];
extern void func_8010B510(void *, void *, s32);
extern u32 LibGpu_get_tw_80109D68(RECT *);
extern u32 LibGpu_get_cs_80109C1C(s16 x, s16 y);
extern u32 LibGpu_get_ce_80109CB4(s16 x, s16 y);
extern u32 LibGpu_get_ofs_80109D4C(u32 x, u32 y);
extern u32 LibGpu_get_mode_80109BFC(s32 dfe, s32 dtd, s32 tpage);

typedef struct {
    u8 pad[0x38];
    u32 (*status)(void);                // LIBGPU sys.o _status (GPU jump table +0x38)
} GpuFuncs;
extern GpuFuncs *D_80116440_gpuJtbPtr;

void SetDrawMode_80109740(DR_X *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw) {
    p->len = 2;
    p->code[0] = LibGpu_get_mode_80109BFC(dfe, dtd, tpage & 0xFFFF);
    p->code[1] = LibGpu_get_tw_80109D68(tw);
}
