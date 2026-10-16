#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);

s32 ZakoAI_Type0D_PlayerInRange_801423E4(Zako *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, (s32) z->searchRadius) == 0;
}
