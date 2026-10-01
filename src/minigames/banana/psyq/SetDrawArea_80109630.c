#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    u8 addr[3];
    u8 len;
    u32 code[2];
} DR_X;

extern u8 D_801164B4_gpuDispEnv[];
extern void func_8010B510(void *, void *, s32);
extern u32 LibGpu_get_tw_80109D68(RECT16 *);
extern u32 LibGpu_get_cs_80109C1C(s32, s32);
extern u32 LibGpu_get_ce_80109CB4(s32, s32);
extern u32 LibGpu_get_ofs_80109D4C(s32, s32);
extern u32 LibGpu_get_mode_80109BFC(s32, s32, u32);

typedef struct {
    u8 pad[0x38];
    u32 (*status)(void);                // LIBGPU sys.o _status (GPU jump table +0x38)
} GpuFuncs;
extern GpuFuncs *D_80116440_gpuJtbPtr;

void SetDrawArea_80109630(DR_X *p, RECT16 *r) {
    p->len = 2;
    p->code[0] = LibGpu_get_cs_80109C1C(r->x, r->y);
    p->code[1] = LibGpu_get_ce_80109CB4((s16)(r->x + r->w - 1), (s16)(r->y + r->h - 1));
}
