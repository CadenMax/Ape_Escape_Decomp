#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 ZakoAI_Type0F_CheckTrigger_8013D49C(Zako *arg0) {
    s16 num;
    s32 ret;

    num = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    ret = 0;
    if (D_800EC2C8_playerPosY <= num) {
        if (D_800EC2C8_playerPosY > arg0->posY) {
            ret = Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0x600) != 0;
        }
    }
    return ret;
}
