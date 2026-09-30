#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 ZakoAI_Type0F_CanEmerge_8013E7F4(Zako *z) {
    s32 ret;
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    ret = 0;
    if (D_800EC2C8_playerPosY <= groundY) {
        if (D_800EC2C8_playerPosY > z->posY) {
            ret = Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x600) != 0;
        }
    }
    return ret;
}
