#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

extern u32 D_801164E0_com[];
extern char D_801003D8_moveImageStr[];
extern void LibGpu_checkRECT_801088D4(char *, RECT *);

s32 MoveImage_80108BD8(RECT *rect, s32 x, s32 y) {
    LibGpu_checkRECT_801088D4(D_801003D8_moveImageStr, rect);

    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }

    D_801164E0_com[2] = *(u32 *)&rect->x;
    D_801164E0_com[3] = (y << 16) | (x & 0xFFFF);
    D_801164E0_com[4] = *(u32 *)&rect->w;
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->cwc, D_801164E0_com, 0x14, 0);
}
