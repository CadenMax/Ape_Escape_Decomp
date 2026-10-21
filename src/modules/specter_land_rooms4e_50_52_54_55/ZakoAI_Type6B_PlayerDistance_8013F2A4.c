#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);

s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *z) {
    s32 dist;

    if (Zako_IsPlayerOutOfRangeY_8005650C(z, z->posY) != 0) {
        return -1;
    }

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - z->posX, 0, D_800EC2A0_player.posZ - z->posZ);
    if (dist > 0x1400) {
        return -1;
    }

    return dist;
}
