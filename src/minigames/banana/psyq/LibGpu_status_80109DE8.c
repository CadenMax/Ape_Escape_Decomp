// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116550_gpuStatus
#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Declared as `u32 *D_80116550_gpuStatus` (mini3_libgpu.h declares `volatile u32 *D_80116550_gpuStatus`): the shipped
// code in this file needs it.
extern u32 *D_80116550_gpuStatus;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_181C: reads the GPU status register.
u32 LibGpu_status_80109DE8(void) {
    return *D_80116550_gpuStatus;
}
