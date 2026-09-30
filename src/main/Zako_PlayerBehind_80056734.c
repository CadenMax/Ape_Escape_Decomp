#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);

s32 Zako_PlayerBehind_80056734(Zako *arg0, s32 arg1, s32 arg2, s16 arg3) {
    Zako *p;

    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, arg3) != 0) {
        return 0;
    }
    p = arg0;
    return Zako_IsInViewCone_800565E4(p, arg1, arg2, (s16) ((u16)p->posX - D_800EC2A0_player.posX), (s16) ((u16)p->posZ - D_800EC2A0_player.posZ));
}
