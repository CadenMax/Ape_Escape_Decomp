#include "ctx.h"
#include "libetc.h"
#include "mini3_libgpu.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_28B0: arms the GPU timeout: VSync(-1) + 0xF0.
void LibGpu_set_alarm_8010AE7C(void) {
    D_80116584_gpuTimeout = VSync(-1) + 0xF0;
    D_80116588_gpuTimeoutCount = 0;
}
