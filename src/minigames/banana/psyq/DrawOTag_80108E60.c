#include "ctx.h"
#include "mini3_libgpu.h"

extern u8 D_8011644A_gpuDebugLevel;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern u8 D_80100414_drawOTagFmt[];

void DrawOTag_80108E60(s32 ot) {
    if (D_8011644A_gpuDebugLevel >= 2) {
        D_80116444_gpuPrintf(&D_80100414_drawOTagFmt, ot);
    }

    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->cwc, ot, 0, 0);
}
