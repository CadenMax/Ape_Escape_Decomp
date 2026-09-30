#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(s32 x, s32 y, s32 z);

void ZakoAI_Type3F_SpikeInTerritory_8013F9C0(Zako *arg0, s32 arg1) {
    Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius + arg1);
}
