#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 x, s32 y, s32 z);

s32 ZakoAI_Type42_ReloadTime_801404EC(Zako *self) {
    s32 dist;
    s32 ret;

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - self->posX, 0, D_800EC2A0_player.posZ - self->posZ);
    if (dist >= 0x400) {
        ret = (dist * 50) / 3584;
    } else {
        ret = 30;
    }

    return ret;
}
