#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern void VectorNormalSS(s16 *, s16 *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);

void ZakoAI_Type16_PlaceNearPlayer_8013DD94(Zako *z) {
    s16 dir[4];

    dir[0] = z->homeX - D_800EC2A0_player.posX;
    dir[1] = 0;
    dir[2] = z->homeZ - D_800EC2A0_player.posZ;
    VectorNormalSS(dir, dir);
    z->posX = D_800EC2A0_player.posX + (((s32)(dir[0] << 16) >> 16) >> 2);
    z->posZ = D_800EC2A0_player.posZ + (((s32)(dir[2] << 16) >> 16) >> 2);
    z->posY = Zako_GetGroundY_80056C78(z, 0, 0, 0) - 0x400;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
}
