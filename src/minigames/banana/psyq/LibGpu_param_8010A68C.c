// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116550_gpuStatus
#include "ctx.h"
#include "mini3_libgpu.h"

// Declared as `u32 *D_80116550_gpuStatus` (mini3_libgpu.h declares `volatile u32 *D_80116550_gpuStatus`): the shipped
// code in this file needs it.
extern u32 *D_80116550_gpuStatus;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_20C0: GP1 0x10 GPU-info read (same file: 8010A6BC wrapper that queues a command).
u32 LibGpu_param_8010A68C(u32 cmd) {
    *D_80116550_gpuStatus = cmd | 0x10000000;
    return *D_8011654C_gpuData & 0xFFFFFF;
}

void LibGpu_addque_8010A6BC(s32 exec, s32 param, s32 mode) {
    LibGpu_addque2_8010A6E0((s32 (*)(u32 *, u32))exec, (u32 *)param, 0, mode);
}
