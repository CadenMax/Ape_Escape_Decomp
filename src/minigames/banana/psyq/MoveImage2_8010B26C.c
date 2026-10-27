#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"
#include "libetc.h"

static inline void set_alarm(void)
{
    D_80116584_gpuTimeout = VSync(-1) + 0xF0;
    D_80116588_gpuTimeoutCount = 0;
}

s32 MoveImage2_8010B26C(RECT *rect, s32 x, s32 y)
{
    LibGpu_checkRECT_801088D4(D_801003D8_moveImageStr, rect);
    set_alarm();

    while ((*D_8011655C_gpuDmaChcr & 0x1000000) || !(*D_80116550_gpuStatus & 0x4000000)) {
        if (LibGpu_get_alarm_8010AEB0()) {
            return -1;
        }
    }

    DMACallback(2, LibGpu_GPU_dummy_8010B4AC);

    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }

    D_801164E0_com[2] = *(u32 *)&rect->x;
    D_801164E0_com[3] = (y << 16) | (x & 0xFFFF);
    D_801164E0_com[4] = *(u32 *)&rect->w;
    D_80116440_gpuJtbPtr->cwc(D_801164E0_com);
    return 0;
}
