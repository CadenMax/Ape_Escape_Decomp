#include "ctx.h"
#include "zako.h"

extern s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);

// // Type1D guard state, same as 044800 func_8013D444: viewRadius -0x3C / 0x3C by the 0x96 Spike box, flags bit 7 (no damage) within 0x64.
void func_8013E67C(Zako *arg0) {
    if (Spike_IsWithinBoxXYZ_80056ECC(arg0, 0x96) != 0) {
        arg0->viewRadius = -0x3C;
    } else {
        arg0->viewRadius = 0x3C;
    }
    if (Spike_IsWithinBoxXYZ_80056ECC(arg0, 0x64) != 0) {
        arg0->flags.w |= 0x80;
    } else {
        arg0->flags.w &= ~0x80;
    }
}
