#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
u8 D_8010035C_setDispMaskFmt[] = "SetDispMask(%d)...\n";

void SetDispMask_801087D4(s32 mask) {
    if (D_80116448_gpuEnv.debug >= 2) {
        D_80116444_gpuPrintf(D_8010035C_setDispMaskFmt, mask);
    }

    if (mask == 0) {
        LibGpu_memset_8010B4D4((s8 *)&D_80116448_gpuEnv.disp, -1, 0x14);
    }

    D_80116440_gpuJtbPtr->ctl(mask ? 0x03000000 : 0x03000001);
}
