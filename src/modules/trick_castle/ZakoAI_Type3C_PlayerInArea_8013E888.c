#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type3C_PlayerInArea_8013E888(Zako *z) {
    if ((Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0) && ((z->posY - 0x12C) < D_800EC2C8_playerPosY)) {
        return 1;
    }

    return 0;
}
