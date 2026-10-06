#include "ctx.h"

extern void *VSync(int);
extern void *D_80116584_gpuTimeout;
extern void *D_80116588_gpuTimeoutCount;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_28B0: arms the GPU timeout: VSync(-1) + 0xF0.
void LibGpu_set_alarm_8010AE7C(void) {
    D_80116584_gpuTimeout = (void *)((char *)VSync(-1) + 0xF0);
    D_80116588_gpuTimeoutCount = 0;
}
