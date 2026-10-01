#include "ctx.h"

typedef struct {
    u8 version;
    u8 que;
    u8 debug;
    u8 reverse;
    s16 w;
    s16 h;
    u8 pad8[4];
    void *drawSyncCb;
    u8 draw[0x5C];
    u8 disp[0x14];
} GEnv;

typedef struct {
    u8 pad0[0x34];
    s32 (*reset)(s32);                  // LIBGPU sys.o _reset (GPU jump table +0x34)
} GpuFuncs;

extern GEnv D_80116448_gpuEnv;
extern void (*D_80116444_gpuPrintf)();
extern GpuFuncs *D_80116440_gpuJtbPtr;
extern u8 D_80116400_gpuJtb[];
extern s32 D_801164C8_vramWidths[];
extern s32 D_801164D4_vramHeights[];
extern char D_801002CC_resetGraphJtbFmt[];
extern char D_801002EC_resetGraphFmt[];
extern char D_80100300_setGraphDebugFmt[];
extern char D_8010032C_setGraphQueFmt[];
extern void func_8010B550(char *, ...);
extern void LibGpu_memset_8010B4D4(void *, s32, s32);
extern void func_801111C0(void);
extern void func_8010B500(u32);
extern s32 LibGpu_reset_8010ABF0(s32);
extern void func_80111220(s32, s32);

s32 SetGraphQueue_801086C0(s32 mode) {
    s32 old = D_80116448_gpuEnv.que;

    if (D_80116448_gpuEnv.debug >= 2) {
        do {
            D_80116444_gpuPrintf(D_8010032C_setGraphQueFmt, mode);
        } while (0);
    }
    if (mode != D_80116448_gpuEnv.que) {
        D_80116440_gpuJtbPtr->reset(1);
        D_80116448_gpuEnv.que = mode;
        func_80111220(2, 0);
    }
    return old;
}
