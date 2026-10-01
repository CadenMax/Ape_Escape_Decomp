#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void (*ctrl)(s32);
} GpuCw;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 debug;
    u8 pad3[0x6C - 3];
    u8 disp[0x14];
} GEnv;

extern GEnv D_80116448_gpuEnv;
extern GpuCw *D_80116440_gpuJtbPtr;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern u8 D_8010035C_setDispMaskFmt[];
extern void LibGpu_memset_8010B4D4(void *, s32, s32);

void SetDispMask_801087D4(s32 mask) {
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_8010035C_setDispMaskFmt, mask);
    }
    if (mask == 0) {
        LibGpu_memset_8010B4D4(D_80116448_gpuEnv.disp, -1, 0x14);
    }
    D_80116440_gpuJtbPtr->ctrl(mask ? 0x03000000 : 0x03000001);
}
