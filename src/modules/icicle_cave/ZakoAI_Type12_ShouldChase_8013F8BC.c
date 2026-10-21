#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 D_801422E0_type12ChaseMinY;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type12_ShouldChase_8013F8BC(Zako *z) {
    s32 result;

    result = 0;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->areaRadius) == 0) {
        result = (D_800EC2C8_playerPosY < D_801422E0_type12ChaseMinY) ^ 1;
    }

    return result;
}
