#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Player_WithinXZ_80057114(s32 arg0, s32 arg1, s32 arg2);

s32 ZakoAI_Type0F_CheckTrigger_80140168(Zako *z) {
    s16 groundY;
    s32 playerY;
    s32 ret;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    playerY = D_800EC2C8_playerPosY;
    ret = 0;

    if ((groundY >= playerY) && (z->posY < playerY)) {
        ret = Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x600) != 0;
    }

    return ret;
}
