#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 x, s32 y, s32 z);

void ZakoAI_Type6F_ResetWhenAway_8013E1B4(Zako *z) {
    if (z->flags.w & 1) {
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) == 0) {
            z->flags.w &= ~1;
        }
    }
}
