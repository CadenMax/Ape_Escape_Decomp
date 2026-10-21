#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Player_IsWithinBoxXZ_80056F8C(Zako *, void *);

s32 Zako_IsSpikeInBoxXZ_80057084(Zako *z, void *box) {
    s32 ret;

    ret = 0;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, z->searchRadius) == 0) {
        ret = Player_IsWithinBoxXZ_80056F8C(z, box) != 0;
    }

    return ret;
}
