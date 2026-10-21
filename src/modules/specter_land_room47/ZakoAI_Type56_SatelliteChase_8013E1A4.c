#include "ctx.h"
#include "amusec1boss.h"
#include "player.h"

extern s32 D_800EC2C8_playerPosY;
extern Player D_800EC2A0_player;
extern void ZakoAI_Type56_SatelliteTurnToward_8013E098(Type56Satellite *, s16, s16);
extern int abs(int);

void ZakoAI_Type56_SatelliteChase_8013E1A4(Type56Satellite *sat) {
    s32 now;
    s32 base;
    s32 diff;

    now = D_800EC2C8_playerPosY;
    base = sat->posY;
    diff = (now - base) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            sat->posY = base + 0xC;
        } else if (diff < 0) {
            sat->posY = base - 0xC;
        }
    }

    ZakoAI_Type56_SatelliteTurnToward_8013E098(sat, (s16) (D_800EC2A0_player.posX - sat->posX), (s16) (D_800EC2A0_player.posZ - sat->posZ));
    sat->posX += (sat->dir.vx * 5) >> 9;
    sat->posZ += (sat->dir.vz * 5) >> 9;
}
