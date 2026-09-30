#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Spike_IsWithinBoxXZ_80056F8C(Zako *, void *);

s32 Zako_IsSpikeInBoxXZ_80057084(Zako *arg0, void *arg1) {
    s32 ret;

    ret = 0;
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, arg0->searchRadius) == 0) {
        ret = Spike_IsWithinBoxXZ_80056F8C(arg0, arg1) != 0;
    }
    return ret;
}
