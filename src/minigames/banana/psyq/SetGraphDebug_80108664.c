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
extern void LibGpu_memset_8010B4D4(s8 *dst, s8 val, s32 n);
extern void ResetCallback(void);
extern void GPU_cw(u32);
extern s32 LibGpu_reset_8010ABF0(s32);
extern void DMACallback(s32, s32);

s32 SetGraphDebug_80108664(s32 level) {
    s32 old = D_80116448_gpuEnv.debug;

    D_80116448_gpuEnv.debug = level;
    if (D_80116448_gpuEnv.debug) {
        D_80116444_gpuPrintf(D_80100300_setGraphDebugFmt, D_80116448_gpuEnv.debug, D_80116448_gpuEnv.version, D_80116448_gpuEnv.reverse);
    }

    return old;
}
