#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

extern void func_8010A990(void);

// Psy-Q 4.1 LIBGPU sys.o GPU_dummy (the v41 LIBGPU.A.lib symbol at this offset; PsyQ 4.5 calls the same code _GPU_ResetCallback), same code as main 0x8002B250: DMACallback(2, queue runner).
void LibGpu_GPU_dummy_8010B4AC(void)
{
    DMACallback(2, func_8010A990);
}
