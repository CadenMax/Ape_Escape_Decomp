#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 a, s32 b, s32 c);

void ZakoAI_Type52_CheckPlayerInArea_8013FDF0(Zako *z) {
    if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
        z->state = 2;
        z->unkA8 = 0x280;
        z->flags.w = z->flags.w & 0xFFFEFFFF;
    }
}
