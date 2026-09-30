#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void func_80030200(s16 *, s16 *);

void Zako_SetVelTowardPlayer_80053B64(Zako *arg0, s32 arg1) {
    s16 buf[3];

    buf[0] = D_800EC2A0_player.posX - arg0->posX;
    buf[1] = 0;
    buf[2] = D_800EC2A0_player.posZ - arg0->posZ;
    func_80030200(buf, buf);
    arg0->velX = (buf[0] * arg1) >> 12;
    arg0->velZ = (buf[2] * arg1) >> 12;
}
