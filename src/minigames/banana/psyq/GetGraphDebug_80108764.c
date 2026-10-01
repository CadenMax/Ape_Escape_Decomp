#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 debug;
    u8 pad3[9];
    void *drawSyncCb;
} GEnv;

extern GEnv D_80116448_gpuEnv;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern u8 D_80100340_drawSyncCallbackFmt[];

s32 GetGraphDebug_80108764(void) {
    return D_80116448_gpuEnv.debug;
}

void *func_80108774(void *cb) {
    void *old;
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_80100340_drawSyncCallbackFmt, (s32)cb);
    }
    old = D_80116448_gpuEnv.drawSyncCb;
    D_80116448_gpuEnv.drawSyncCb = cb;
    return old;
}
