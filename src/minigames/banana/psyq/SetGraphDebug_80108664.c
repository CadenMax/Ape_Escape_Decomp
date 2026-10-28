#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern char D_80100300_setGraphDebugFmt[];

s32 SetGraphDebug_80108664(s32 level) {
    s32 old = D_80116448_gpuEnv.debug;

    D_80116448_gpuEnv.debug = level;
    if (D_80116448_gpuEnv.debug) {
        D_80116444_gpuPrintf(D_80100300_setGraphDebugFmt, D_80116448_gpuEnv.debug, D_80116448_gpuEnv.version, D_80116448_gpuEnv.reverse);
    }

    return old;
}
