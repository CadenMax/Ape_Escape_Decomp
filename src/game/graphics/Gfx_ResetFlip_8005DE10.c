#include "ctx.h"

typedef struct {
    s16 vsyncCount;                     // vsyncs counted by Gfx_VSyncFlip; reset to 0 when a queued flip is applied
    s16 pending;                        // 1 = a flip is queued (Gfx_QueueFlip); Gfx_VSyncFlip clears it once applied, Gfx_WaitFlip spins while it is set
} Struct800B9880;

extern Struct800B9880 D_800B9880_vsyncFlip;

void Gfx_ResetFlip_8005DE10(void) {
    D_800B9880_vsyncFlip.pending = 0;
    D_800B9880_vsyncFlip.vsyncCount = 0;
}
