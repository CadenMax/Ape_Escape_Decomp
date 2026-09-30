#include "ctx.h"
#include "player.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern int abs(int);

void ZakoAI_Type5F_Chase_8013D538(Zako *arg0) {
    s32 diff;

    diff = (D_800EC2C8_playerPosY - arg0->posY) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            arg0->posY = arg0->posY + 0xC;
        } else if (diff < 0) {
            arg0->posY = arg0->posY - 0xC;
        }
    }
    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->posX), (s16) (D_800EC2A0_player.posZ - arg0->posZ), 0, arg0->turnSpeed);
    arg0->posX = arg0->posX + ((arg0->dir.vx * 35) >> 12);
    arg0->posZ = arg0->posZ + ((arg0->dir.vz * 35) >> 12);
}
