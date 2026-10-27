// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116550_gpuStatus
#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Declared as `u32 *D_80116550_gpuStatus` (mini3_libgpu.h declares `volatile u32 *D_80116550_gpuStatus`): the shipped
// code in this file needs it.
extern u32 *D_80116550_gpuStatus;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2038: writes n words to GP0 by CPU.
s32 LibGpu_cwb_8010A604(u32 *p, s32 n) {
    s32 i;

    *D_80116550_gpuStatus = 0x04000000;

    for (i = n - 1; i != -1; i--) {
        *D_8011654C_gpuData = *p++;
    }

    return 0;
}
