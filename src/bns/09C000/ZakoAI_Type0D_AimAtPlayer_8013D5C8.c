#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *v0, SVECTOR *v1);

void ZakoAI_Type0D_AimAtPlayer_8013D5C8(Zako *arg0) {
    SVECTOR *tmp;

    arg0->dir.vx = D_800EC2A0_player.posX - arg0->posX;
    arg0->dir.vy = D_800EC2A0_player.posY - arg0->posY;
    arg0->dir.vz = D_800EC2A0_player.posZ - arg0->posZ;
    tmp = &arg0->dir;
    func_80030200(tmp, tmp);
}
