#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);

void ZakoAI_Type0D_AimAtPlayer_8014246C(Zako *z) {
    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    VectorNormalSS(&z->dir, &z->dir);
}
