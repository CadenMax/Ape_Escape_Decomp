#include "ctx.h"
#include "player.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);
extern Player D_800EC2A0_player;

s32 Zako_SeesPlayer_800567D8(Zako *z, s32 fovDeg, s32 minDot, s16 radius) {
    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, radius) != 0) {
        return 0;
    }

    return Zako_IsInViewCone_800565E4(z, fovDeg, minDot,
                         (s16)(D_800EC2A0_player.posX - (u16)z->posX),
                         (s16)(D_800EC2A0_player.posZ - (u16)z->posZ));
}
