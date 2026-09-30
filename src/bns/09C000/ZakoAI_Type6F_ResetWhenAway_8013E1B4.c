#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 x, s32 y, s32 z);

void ZakoAI_Type6F_ResetWhenAway_8013E1B4(Zako *arg0) {
    if (arg0->flags.w & 1) {
        if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) == 0) {
            arg0->flags.w &= ~1;
        }
    }
}
