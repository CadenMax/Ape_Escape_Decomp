#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 Spike_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);

s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, arg0->searchRadius) == 0) {
        var_v0 = Spike_IsWithinBoxXYZ_80056ECC(arg0, arg1) != 0;
    }
    return var_v0;
}
