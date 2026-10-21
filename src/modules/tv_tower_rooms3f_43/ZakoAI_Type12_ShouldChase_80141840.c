#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80144850_type12HeightGate;

extern s32 Zako_SeesPlayerFromHome_80056694(Zako *, s32, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type12_ShouldChase_80141840(Zako *z, s32 arg1) {
    u32 ret;
    u32 pastGate;
    u8 temp_s2;

    pastGate = (D_800EC2C8_playerPosY < D_80144850_type12HeightGate) ^ 1;
    temp_s2 = pastGate;

    if (arg1 != 0) {
        ret = 0;

        if (Zako_SeesPlayerFromHome_80056694(z, 0x5A, 0xB50) != 0) {
            ret = ret < pastGate;
        }

        return ret;
    }

    ret = 0;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->areaRadius) == 0) {
        ret = ret < temp_s2;
    }

    return ret;
}
