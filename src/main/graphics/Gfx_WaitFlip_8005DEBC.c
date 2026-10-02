#include "ctx.h"

typedef struct Unk800B9880 {
    u16 vsyncCount;                     // vsyncs counted by Gfx_VSyncFlip; reset to 0 when a queued flip is applied
    u16 pending;                        // 1 = a flip is queued (Gfx_QueueFlip); Gfx_VSyncFlip clears it once applied, Gfx_WaitFlip spins while it is set
    s32 drawEnv;                        // DRAWENV * for PutDrawEnv (Gfx_QueueFlip arg 0)
    s32 dispEnv;                        // DISPENV * for PutDispEnv (Gfx_QueueFlip arg 1)
    s32 ot;                             // OT for DrawOTag (Gfx_QueueFlip arg 2)
    s32 ot2;                            // second OT for DrawOTag, 0 = none (Gfx_QueueFlip arg 3)
} Unk800B9880;

extern Unk800B9880 D_800B9880_vsyncFlip;
extern void func_8002E540(s32);
extern void func_800286EC(s32);

void Gfx_WaitFlip_8005DEBC(void) {
    while (D_800B9880_vsyncFlip.pending != 0) {
        func_8002E540(0);
    }
    func_800286EC(0);
}
