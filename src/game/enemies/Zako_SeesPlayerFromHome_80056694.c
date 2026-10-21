#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);

s32 Zako_SeesPlayerFromHome_80056694(Zako *z, s32 fovDeg, s32 minDot) {
    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) != 0) {
        return 0;
    }

    return Zako_IsInViewCone_800565E4(z, fovDeg, minDot, (s16) (D_800EC2A0_player.posX - (u16)z->posX), (s16) (D_800EC2A0_player.posZ - (u16)z->posZ));
}
