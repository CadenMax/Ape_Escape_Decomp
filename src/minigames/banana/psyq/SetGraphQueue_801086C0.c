#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
char D_8010032C_setGraphQueFmt[] = "SetGrapQue(%d)...\n";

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
        DMACallback(2, 0);
    }

    return old;
}
