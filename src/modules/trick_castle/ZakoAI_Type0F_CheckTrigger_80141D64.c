#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(void *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 ZakoAI_Type0F_CheckTrigger_80141D64(Zako *z) {
    s32 hit;
    s32 playerY;
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    playerY = D_800EC2C8_playerPosY;
    hit = 0;

    if ((groundY >= playerY) && (z->posY < playerY)) {
        hit = Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x600) != 0;
    }

    return hit;
}
