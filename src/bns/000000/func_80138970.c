#include "ctx.h"

typedef struct {
    s16 vx, vy, vz, pad;
} Vec3s;

extern u8 D_800F5B63;

extern void *func_800A3820(void *, s32, s32);
extern void func_80138A00(void);

// Command 25 (D_8013C21C_cmdHandlers[25]): copies the packet's 3 halfwords into an unused SVECTOR; only when the in-game scene D_800F5B60_cutsceneReq+3 is 7 does it call func_80138A00.
void func_80138970(s32 arg0, u16 *arg1) {
    u8 unused[0x40];
    Vec3s sp50;
    Vec3s sp58;

    func_800A3820(&sp58, 0, 8);
    sp58.vx = arg1[0];
    sp58.vy = arg1[1];
    sp58.vz = arg1[2];
    sp50 = sp58;
    if (D_800F5B63 == 7) {
        func_80138A00();
    }
}
