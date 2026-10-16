#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(s32 x, s32 y, s32 z);

void ZakoAI_Type3F_SpikeInTerritory_8013F9C0(Zako *z, s32 margin) {
    Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius + margin); // its v0 is the result Update reads
}
