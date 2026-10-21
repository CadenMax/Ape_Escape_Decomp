#include "ctx.h"
#include "player.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern int abs(int);

void ZakoAI_Type5F_Chase_8013D538(Zako *z) {
    s32 diff;

    diff = (D_800EC2C8_playerPosY - z->posY) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            z->posY = z->posY + 0xC;
        } else if (diff < 0) {
            z->posY = z->posY - 0xC;
        }
    }

    Obj_TurnToward_8005687C(z, (s16) (D_800EC2A0_player.posX - z->posX), (s16) (D_800EC2A0_player.posZ - z->posZ), 0, z->turnSpeed);
    z->posX = z->posX + ((z->dir.vx * 35) >> 12);
    z->posZ = z->posZ + ((z->dir.vz * 35) >> 12);
}
