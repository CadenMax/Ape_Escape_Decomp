#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);

s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *arg0) {
    s32 temp;

    if (Zako_IsPlayerOutOfRangeY_8005650C(arg0, arg0->posY) != 0) {
        return -1;
    }
    temp = Vec_Length_80046638(D_800EC2A0_player.posX - arg0->posX, 0, D_800EC2A0_player.posZ - arg0->posZ);
    if (temp > 0x1400) {
        return -1;
    }
    return temp;
}
