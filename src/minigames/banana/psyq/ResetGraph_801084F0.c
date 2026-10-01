#include "ctx.h"

typedef struct {
    volatile u8 version;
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

s32 ResetGraph_801084F0(s32 mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        func_8010B550(D_801002CC_resetGraphJtbFmt, D_80116400_gpuJtb, &D_80116448_gpuEnv);
    case 5:
        LibGpu_memset_8010B4D4(&D_80116448_gpuEnv, 0, 0x80);
        func_801111C0();
        func_8010B500((u32)D_80116440_gpuJtbPtr & 0xFFFFFF);
        D_80116448_gpuEnv.version = LibGpu_reset_8010ABF0(mode);
        D_80116448_gpuEnv.que = 1;
        D_80116448_gpuEnv.w = D_801164C8_vramWidths[D_80116448_gpuEnv.version];
        D_80116448_gpuEnv.h = D_801164D4_vramHeights[D_80116448_gpuEnv.version];
        LibGpu_memset_8010B4D4(D_80116448_gpuEnv.draw, -1, 0x5C);
        LibGpu_memset_8010B4D4(D_80116448_gpuEnv.disp, -1, 0x14);
        return D_80116448_gpuEnv.version;
    }
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_801002EC_resetGraphFmt, mode);
    }
    return D_80116440_gpuJtbPtr->reset(1);
}
