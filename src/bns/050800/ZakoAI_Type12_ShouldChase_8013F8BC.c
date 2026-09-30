#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 D_801422E0_type12ChaseMinY;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type12_ShouldChase_8013F8BC(Zako *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->areaRadius) == 0) {
        var_v0 = (D_800EC2C8_playerPosY < D_801422E0_type12ChaseMinY) ^ 1;
    }
    return var_v0;
}
