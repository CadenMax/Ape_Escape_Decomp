#include "ctx.h"
#include "player.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *z, s32 x, s32 y, s32 zPos, s16 radius);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);

s32 Zako_PlayerBehind_80056734(Zako *z, s32 fovDeg, s32 minDot, s16 radius) {
    Zako *p;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, radius) != 0) {
        return 0;
    }

    p = z;
    return Zako_IsInViewCone_800565E4(p, fovDeg, minDot, (s16) (p->posX - D_800EC2A0_player.posX), (s16) (p->posZ - D_800EC2A0_player.posZ));
}
