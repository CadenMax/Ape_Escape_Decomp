#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s16, s16);

void Zako_RunFromPlayer_80056148(Zako *arg0, s16 arg1) {
    s16 sp10[3];
    s16 dx;
    s16 dz;
    s16 r;

    dx = (u16)arg0->posX - arg0->homeX;
    sp10[1] = 0;
    sp10[0] = dx;
    dz = (u16)arg0->posZ - arg0->homeZ;
    sp10[2] = dz;
    r = arg0->areaRadius;
    if (((dx * dx) + (dz * dz)) < (r * r)) {
        sp10[0] = (u16)arg0->posX - D_800EC2A0_player.posX;
        sp10[1] = 0;
        sp10[2] = (u16)arg0->posZ - D_800EC2A0_player.posZ;
        Zako_SetMoveDir_80055544(arg0, sp10, arg1, 0);
        return;
    }
    arg0->velX = 0;
    arg0->velZ = 0;
}
