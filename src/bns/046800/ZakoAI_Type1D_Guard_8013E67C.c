#include "ctx.h"
#include "zako.h"

extern s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);

// // Type1D guard state, same as 044800 func_8013D444: viewRadius -0x3C / 0x3C by the 0x96 Spike box, flags bit 7 (no damage) within 0x64.
void ZakoAI_Type1D_Guard_8013E67C(Zako *z) {
    if (Spike_IsWithinBoxXYZ_80056ECC(z, 0x96) != 0) {
        z->viewRadius = -0x3C;
    } else {
        z->viewRadius = 0x3C;
    }
    if (Spike_IsWithinBoxXYZ_80056ECC(z, 0x64) != 0) {
        z->flags.w |= 0x80;
    } else {
        z->flags.w &= ~0x80;
    }
}
