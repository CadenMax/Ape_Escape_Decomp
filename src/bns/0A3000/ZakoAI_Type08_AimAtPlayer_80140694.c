#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *a, SVECTOR *b);

void ZakoAI_Type08_AimAtPlayer_80140694(Zako *arg0) {
    SVECTOR *sp;

    arg0->dir.vx = D_800EC2A0_player.posX - arg0->posX;
    arg0->dir.vy = D_800EC2A0_player.posY - arg0->posY;
    arg0->dir.vz = D_800EC2A0_player.posZ - arg0->posZ;
    sp = &arg0->dir;
    func_80030200(sp, sp);
}
