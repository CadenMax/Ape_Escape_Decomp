// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116444_gpuPrintf
#include "ctx.h"
#include "mini3_libgpu.h"

// Declared as `void (*D_80116444_gpuPrintf)()` (mini3_libgpu.h declares `void (*D_80116444_gpuPrintf)(void *, s32)`):
// the shipped code in this file needs it.
extern void (*D_80116444_gpuPrintf)();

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
