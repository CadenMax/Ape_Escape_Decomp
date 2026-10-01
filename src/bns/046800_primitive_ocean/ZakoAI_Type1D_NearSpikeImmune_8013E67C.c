#include "ctx.h"
#include "zako.h"

extern s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);

// Type1D state 4 (probably a guard), same as 044800 ZakoAI_Type1D_NearSpikeImmune_8013D444: viewRadius -0x3C / 0x3C by the 0x96 Spike box, flags bit 7 within 0x64 (ZakoAI_Type1D_CheckHits then skips Zako_TakeHit).
void ZakoAI_Type1D_NearSpikeImmune_8013E67C(Zako *z) {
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
