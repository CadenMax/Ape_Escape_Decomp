#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s16, s16, s16);

s32 ZakoAI_Type38_PlayerNearHome_8013D210(Zako *arg0) {
    return Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius);
}
