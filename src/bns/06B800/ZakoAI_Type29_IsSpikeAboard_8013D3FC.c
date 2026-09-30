#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type29_IsSpikeAboard_8013D3FC(Zako *arg0) {
    s32 ret;
    s32 limit;

    ret = 0;
    limit = D_800EC2C8_playerPosY + 0xAA;
    if ((u32) (arg0->rootTrans[1] - limit) < 0x32U) {
        ret = Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0xC8) == 0;
    }
    return ret;
}
