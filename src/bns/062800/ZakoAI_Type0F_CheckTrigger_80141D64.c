#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(void *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 ZakoAI_Type0F_CheckTrigger_80141D64(Zako *arg0) {
    s32 var_a0;
    s32 lim;
    s16 temp;

    temp = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    lim = D_800EC2C8_playerPosY;
    var_a0 = 0;
    if ((temp >= lim) && (arg0->posY < lim)) {
        var_a0 = Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0x600) != 0;
    }
    return var_a0;
}
