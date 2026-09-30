#include "ctx.h"
#include "zako.h"

extern s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);

// Type1D state 4 of ZakoAI_Type1D_Update_8013D67C (probably a guard): viewRadius = -0x3C while Spike is within the 0x96 box (Spike_IsWithinBoxXYZ) else 0x3C; flags bit 7 while within 0x64, which makes ZakoAI_Type1D_CheckHits skip Zako_TakeHit. Same as 046800 ZakoAI_Type1D_NearSpikeImmune_8013E67C.
void ZakoAI_Type1D_NearSpikeImmune_8013D444(Zako *z) {
    s32 radius;

    radius = Spike_IsWithinBoxXYZ_80056ECC(z, 0x96);
    if (radius == 0) {
        radius = 0x3C;
    } else {
        radius = -0x3C;
    }
    z->viewRadius = radius;
    if (Spike_IsWithinBoxXYZ_80056ECC(z, 0x64) != 0) {
        z->flags.w = z->flags.w | 0x80;
    } else {
        z->flags.w = z->flags.w & ~0x80;
    }
}
