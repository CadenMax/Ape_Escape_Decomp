#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void VectorNormalSS(SVECTOR *dst, SVECTOR *src);

void ZakoAI_Type0D_AimAtPlayer_8013D744(Zako *z) {
    SVECTOR *vec;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    vec = &z->dir;
    VectorNormalSS(vec, vec);
}
