#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type3C_PlayerInArea_8013E888(Zako *arg0) {
    if ((Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->searchRadius) == 0) && ((arg0->posY - 0x12C) < D_800EC2C8_playerPosY)) {
        return 1;
    }
    return 0;
}
