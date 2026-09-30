#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void func_80030200(s16 *, s16 *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);

void ZakoAI_Type16_PlaceNearPlayer_8013DD94(Zako *arg0) {
    s16 buf[4];

    buf[0] = arg0->homeX - D_800EC2A0_player.posX;
    buf[1] = 0;
    buf[2] = arg0->homeZ - D_800EC2A0_player.posZ;
    func_80030200(buf, buf);
    arg0->posX = D_800EC2A0_player.posX + (((s32)(buf[0] << 16) >> 16) >> 2);
    arg0->posZ = D_800EC2A0_player.posZ + (((s32)(buf[2] << 16) >> 16) >> 2);
    arg0->posY = Zako_GetGroundY_80056C78(arg0, 0, 0, 0) - 0x400;
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
}
