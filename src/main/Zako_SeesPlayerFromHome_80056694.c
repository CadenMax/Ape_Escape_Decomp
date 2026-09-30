#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);

s32 Zako_SeesPlayerFromHome_80056694(Zako *arg0, s32 arg1, s32 arg2) {
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->searchRadius) != 0) {
        return 0;
    }
    return Zako_IsInViewCone_800565E4(arg0, arg1, arg2, (s16) (D_800EC2A0_player.posX - (u16)arg0->posX), (s16) (D_800EC2A0_player.posZ - (u16)arg0->posZ));
}
