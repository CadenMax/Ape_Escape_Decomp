#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);

s32 ZakoAI_Type0D_PlayerInRange_801423E4(Zako *arg0) {
    return Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, (s32) arg0->searchRadius) == 0;
}
