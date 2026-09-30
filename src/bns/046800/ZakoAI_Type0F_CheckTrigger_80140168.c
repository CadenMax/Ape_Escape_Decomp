#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Player_WithinXZ_80057114(s32 arg0, s32 arg1, s32 arg2);

s32 ZakoAI_Type0F_CheckTrigger_80140168(Zako *arg0) {
    s16 tmp;
    s32 lim;
    s32 ret;

    tmp = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    lim = D_800EC2C8_playerPosY;
    ret = 0;
    if ((tmp >= lim) && (arg0->posY < lim)) {
        ret = Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0x600) != 0;
    }
    return ret;
}
