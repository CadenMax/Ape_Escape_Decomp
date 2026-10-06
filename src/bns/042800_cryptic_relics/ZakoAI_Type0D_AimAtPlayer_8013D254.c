#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void VectorNormalSS(s16 *a, s16 *b);

void ZakoAI_Type0D_AimAtPlayer_8013D254(Zako *z) {
    s16 *dir;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    dir = &z->dir.vx;
    VectorNormalSS(dir, dir);
}
