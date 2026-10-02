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

extern void func_80028F1C(s32);
extern void func_80028D50(s32);
extern void func_80028CE0(s32);

void Gfx_VSyncFlip_8005DE24(void) {
    s32 count;

    count = D_800B9880_vsyncFlip.vsyncCount + 1;
    if (D_800B9880_vsyncFlip.pending == 0) {
        D_800B9880_vsyncFlip.vsyncCount = count;
        return;
    }
    if (count >= 2) {
        func_80028F1C(D_800B9880_vsyncFlip.dispEnv);
        func_80028D50(D_800B9880_vsyncFlip.drawEnv);
        func_80028CE0(D_800B9880_vsyncFlip.ot);
        if (D_800B9880_vsyncFlip.ot2 != 0) {
            func_80028CE0(D_800B9880_vsyncFlip.ot2);
        }
        count = 0;
        D_800B9880_vsyncFlip.pending = 0;
    }
    D_800B9880_vsyncFlip.vsyncCount = count;
}
