#include "ctx.h"
#include "zako.h"

typedef struct Sub8013D6F0 Sub8013D6F0;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type0D_PlayerInRange_8013D6BC(Zako *arg0) {
    return Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->searchRadius) == 0;
}
