#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 ZakoAI_Type08_PlayerNearHome_801406FC(Zako *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, 0x800) == 0;
}
