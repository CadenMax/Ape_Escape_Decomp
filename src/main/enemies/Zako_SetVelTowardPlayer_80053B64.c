#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void func_80030200(s16 *, s16 *);

void Zako_SetVelTowardPlayer_80053B64(Zako *z, s32 speed) {
    s16 dir[3];

    dir[0] = D_800EC2A0_player.posX - z->posX;
    dir[1] = 0;
    dir[2] = D_800EC2A0_player.posZ - z->posZ;
    func_80030200(dir, dir);
    z->velX = (dir[0] * speed) >> 12;
    z->velZ = (dir[2] * speed) >> 12;
}
