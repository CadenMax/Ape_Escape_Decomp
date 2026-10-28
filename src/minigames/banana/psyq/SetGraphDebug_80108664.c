#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
char D_80100300_setGraphDebugFmt[] = "SetGraphDebug:level:%d,type:%d reverse:%d\n";

s32 SetGraphDebug_80108664(s32 level) {
    s32 old = D_80116448_gpuEnv.debug;

    D_80116448_gpuEnv.debug = level;
    if (D_80116448_gpuEnv.debug) {
        D_80116444_gpuPrintf(D_80100300_setGraphDebugFmt, D_80116448_gpuEnv.debug, D_80116448_gpuEnv.version, D_80116448_gpuEnv.reverse);
    }

    return old;
}
