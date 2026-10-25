#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *z, s32 x, s32 y, s32 zPos, s16 radius);
extern s32 Player_IsWithinBoxXYZ_80056ECC(Zako *arg0, s32 arg1);

s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *z, s32 box) {
    s32 ret;

    ret = 0;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, z->searchRadius) == 0) {
        ret = Player_IsWithinBoxXYZ_80056ECC(z, box) != 0;
    }

    return ret;
}
