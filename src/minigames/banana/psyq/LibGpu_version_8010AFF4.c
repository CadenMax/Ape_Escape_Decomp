// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8011654C_gpuData
#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Declared as `volatile u32 *D_8011654C_gpuData` (mini3_libgpu.h declares `u32 *D_8011654C_gpuData`): the shipped code
// in this file needs it.
extern volatile u32 *D_8011654C_gpuData;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2A28: GPU type probe through GP1 0x10.
s32 LibGpu_version_8010AFF4(s32 mode)
{
    *D_80116550_gpuStatus = 0x10000007;

    if ((*D_8011654C_gpuData & 0xFFFFFF) != 2) {
        *D_8011654C_gpuData = (*D_80116550_gpuStatus & 0x3FFF) | 0xE1001000;
        *D_8011654C_gpuData;
        return 0;
    }

    if (!(mode & 8)) {
        return 1;
    }

    *D_80116550_gpuStatus = 0x9000001;
    return 2;
}
