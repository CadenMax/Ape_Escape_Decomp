#include "ctx.h"
#include "mini3_libgpu.h"

extern void (*D_80116444_gpuPrintf)();
extern u8 D_80116400_gpuJtb[];
extern s32 D_801164C8_vramWidths[];
extern s32 D_801164D4_vramHeights[];
extern char D_801002CC_resetGraphJtbFmt[];
extern char D_801002EC_resetGraphFmt[];
extern char D_80100300_setGraphDebugFmt[];
extern char D_8010032C_setGraphQueFmt[];
extern void printf(char *, ...);
extern void LibGpu_memset_8010B4D4(void *, s32, s32);
extern void ResetCallback(void);
extern void GPU_cw(u32);
extern s32 LibGpu_reset_8010ABF0(s32);
extern void DMACallback(s32, s32);

s32 ResetGraph_801084F0(s32 mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        printf(D_801002CC_resetGraphJtbFmt, D_80116400_gpuJtb, &D_80116448_gpuEnv);
    case 5:
        LibGpu_memset_8010B4D4(&D_80116448_gpuEnv, 0, 0x80);
        ResetCallback();
        GPU_cw((u32)D_80116440_gpuJtbPtr & 0xFFFFFF);
        // A volatile store: the bytes load version back from memory after storing it.
        *(volatile u8 *)&D_80116448_gpuEnv.version = LibGpu_reset_8010ABF0(mode);
        D_80116448_gpuEnv.que = 1;
        D_80116448_gpuEnv.w = D_801164C8_vramWidths[D_80116448_gpuEnv.version];
        D_80116448_gpuEnv.h = D_801164D4_vramHeights[D_80116448_gpuEnv.version];
        LibGpu_memset_8010B4D4(&D_80116448_gpuEnv.draw, -1, 0x5C);
        LibGpu_memset_8010B4D4(&D_80116448_gpuEnv.disp, -1, 0x14);
        return D_80116448_gpuEnv.version;
    }

    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_801002EC_resetGraphFmt, mode);
    }

    return D_80116440_gpuJtbPtr->reset(1);
}
