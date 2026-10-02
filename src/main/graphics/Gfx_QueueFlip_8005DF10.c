#include "ctx.h"

typedef struct {
    s16 vsyncCount;                     // vsyncs counted by Gfx_VSyncFlip; reset to 0 when a queued flip is applied
    s16 pending;                        // 1 = a flip is queued (Gfx_QueueFlip); Gfx_VSyncFlip clears it once applied, Gfx_WaitFlip spins while it is set
    s32 drawEnv;                        // DRAWENV * for PutDrawEnv (Gfx_QueueFlip arg 0)
    s32 dispEnv;                        // DISPENV * for PutDispEnv (Gfx_QueueFlip arg 1)
    s32 ot;                             // OT for DrawOTag (Gfx_QueueFlip arg 2)
    s32 ot2;                            // second OT for DrawOTag, 0 = none (Gfx_QueueFlip arg 3)
} Struct800B9880;

extern Struct800B9880 D_800B9880_vsyncFlip;

extern void Gfx_WaitFlip_8005DEBC(void);

void Gfx_QueueFlip_8005DF10(s32 drawEnv, s32 dispEnv, s32 ot, s32 ot2) {
    Gfx_WaitFlip_8005DEBC();
    D_800B9880_vsyncFlip.drawEnv = drawEnv;
    D_800B9880_vsyncFlip.dispEnv = dispEnv;
    D_800B9880_vsyncFlip.ot = ot;
    D_800B9880_vsyncFlip.ot2 = ot2;
    D_800B9880_vsyncFlip.pending = 1;
}
