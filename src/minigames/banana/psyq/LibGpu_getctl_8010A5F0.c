#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2024: returns the recorded GP1 command byte.
u8 LibGpu_getctl_8010A5F0(s32 n) {
    return D_80118D50_gpuCtlCache[n];
}
