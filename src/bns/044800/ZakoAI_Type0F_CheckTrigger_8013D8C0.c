#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 ZakoAI_Type0F_CheckTrigger_8013D8C0(Zako *arg0) {
    s16 count;
    s32 limit;
    s32 ret;

    count = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    limit = D_800EC2C8_playerPosY;
    ret = 0;
    if (count >= limit) {
        if (arg0->posY < limit) {
            ret = Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0x600) != 0;
        }
    }
    return ret;
}
