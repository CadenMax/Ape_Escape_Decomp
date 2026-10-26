#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

typedef struct { u32 a, b; } W2;

typedef struct { u32 tag; u32 cmd; u32 xy; u32 dst; u32 wh; } Param;
extern Param D_801164E0_com;
extern char D_801003D8_moveImageStr[];
extern void LibGpu_checkRECT_801088D4(char *, RECT *);

s32 MoveImage_80108BD8(RECT *rect, s32 x, s32 y) {
    LibGpu_checkRECT_801088D4(D_801003D8_moveImageStr, rect);

    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }

    D_801164E0_com.xy = ((W2 *)rect)->a;
    D_801164E0_com.dst = (y << 16) | (x & 0xFFFF);
    D_801164E0_com.wh = ((W2 *)rect)->b;
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->cwc, &D_801164E0_com, 0x14, 0);
}
