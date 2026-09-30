#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

s32 ZakoAI_Type09_PlayerOutOfRange_8013D520(Zako *arg0) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = D_800EC2A0_player.posX - arg0->homeX;
    dz = D_800EC2A0_player.posZ - arg0->homeZ;
    r = arg0->searchRadius + 0xC8;
    return (r * r) < ((dx * dx) + (dz * dz));
}
