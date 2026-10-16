#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);

void ZakoAI_Type08_AimAtPlayer_80140694(Zako *z) {
    SVECTOR *dir;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    dir = &z->dir;
    VectorNormalSS(dir, dir);
}
