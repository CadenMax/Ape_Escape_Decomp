#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 a, s32 b, s32 c);

void ZakoAI_Type52_CheckPlayerInArea_8013FDF0(Zako *arg0) {
    if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) != 0) {
        arg0->state = 2;
        arg0->unkA8 = 0x280;
        arg0->flags.w = arg0->flags.w & 0xFFFEFFFF;
    }
}
