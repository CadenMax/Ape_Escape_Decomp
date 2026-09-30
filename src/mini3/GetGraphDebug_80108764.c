#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 debug;
    u8 pad3[9];
    void *drawSyncCb;
} GEnv;

extern GEnv D_80116448;
extern void (*D_80116444)(void *, s32);
extern u8 D_80100340[];

s32 GetGraphDebug_80108764(void) {
    return D_80116448.debug;
}

void *func_80108774(void *arg0) {
    void *old;
    if (D_80116448.debug >= 2) {
        D_80116444(D_80100340, (s32)arg0);
    }
    old = D_80116448.drawSyncCb;
    D_80116448.drawSyncCb = arg0;
    return old;
}
