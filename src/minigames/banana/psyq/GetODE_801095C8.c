#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

u32 GetODE_801095C8(void) {
    return D_80116440_gpuJtbPtr->status() >> 31;
}
