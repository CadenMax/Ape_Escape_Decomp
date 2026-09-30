#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80144850_type12HeightGate;

extern s32 Zako_SeesPlayerFromHome_80056694(Zako *, s32, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type12_ShouldChase_80141840(Zako *arg0, s32 arg1) {
    u32 var_s0;
    u32 temp_s1;
    u8 temp_s2;

    temp_s1 = (D_800EC2C8_playerPosY < D_80144850_type12HeightGate) ^ 1;
    temp_s2 = temp_s1;
    if (arg1 != 0) {
        var_s0 = 0;
        if (Zako_SeesPlayerFromHome_80056694(arg0, 0x5A, 0xB50) != 0) {
            var_s0 = var_s0 < temp_s1;
        }
        return var_s0;
    }
    var_s0 = 0;
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->areaRadius) == 0) {
        var_s0 = var_s0 < temp_s2;
    }
    return var_s0;
}
