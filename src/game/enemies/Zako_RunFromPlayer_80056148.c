#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s16, s16);

void Zako_RunFromPlayer_80056148(Zako *z, s16 speed) {
    s16 d[3];
    s16 dx;
    s16 dz;
    s16 r;

    dx = (u16)z->posX - z->homeX;
    d[1] = 0;
    d[0] = dx;
    dz = (u16)z->posZ - z->homeZ;
    d[2] = dz;
    r = z->areaRadius;
    if (((dx * dx) + (dz * dz)) < (r * r)) {
        d[0] = (u16)z->posX - D_800EC2A0_player.posX;
        d[1] = 0;
        d[2] = (u16)z->posZ - D_800EC2A0_player.posZ;
        Zako_SetMoveDir_80055544(z, d, speed, 0);
        return;
    }

    z->velX = 0;
    z->velZ = 0;
}
