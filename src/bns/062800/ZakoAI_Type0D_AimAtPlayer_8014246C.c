#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *a, SVECTOR *b);

void ZakoAI_Type0D_AimAtPlayer_8014246C(Zako *arg0) {
    arg0->dir.vx = D_800EC2A0_player.posX - arg0->posX;
    arg0->dir.vy = D_800EC2A0_player.posY - arg0->posY;
    arg0->dir.vz = D_800EC2A0_player.posZ - arg0->posZ;
    func_80030200(&arg0->dir, &arg0->dir);
}
