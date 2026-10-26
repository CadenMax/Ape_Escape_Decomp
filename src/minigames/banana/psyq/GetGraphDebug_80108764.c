#include "ctx.h"
#include "mini3_libgpu.h"

extern void (*D_80116444_gpuPrintf)(void *, s32);
extern u8 D_80100340_drawSyncCallbackFmt[];

s32 GetGraphDebug_80108764(void) {
    return D_80116448_gpuEnv.debug;
}

// libgpu DrawSyncCallback
void *DrawSyncCallback_80108774(void *cb) {
    void *old;

    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_80100340_drawSyncCallbackFmt, (s32)cb);
    }

    old = D_80116448_gpuEnv.drawSyncCb;
    D_80116448_gpuEnv.drawSyncCb = cb;
    return old;
}
