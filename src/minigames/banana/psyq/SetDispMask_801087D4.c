#include "ctx.h"
#include "mini3_libgpu.h"

extern void (*D_80116444_gpuPrintf)(void *, s32);
extern u8 D_8010035C_setDispMaskFmt[];
extern void LibGpu_memset_8010B4D4(void *, s32, s32);

void SetDispMask_801087D4(s32 mask) {
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_8010035C_setDispMaskFmt, mask);
    }

    if (mask == 0) {
        LibGpu_memset_8010B4D4(&D_80116448_gpuEnv.disp, -1, 0x14);
    }

    D_80116440_gpuJtbPtr->ctl(mask ? 0x03000000 : 0x03000001);
}
