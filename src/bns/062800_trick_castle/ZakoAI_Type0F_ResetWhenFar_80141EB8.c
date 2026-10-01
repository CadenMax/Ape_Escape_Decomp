#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 r);

void ZakoAI_Type0F_ResetWhenFar_80141EB8(Zako *e) {
    if (Player_WithinXZ_80057114(e->homeX, e->homeZ, 0xA00) == 0) {
        if ((e->flags.w >> 2) & 1) {
            e->state = 1;
            e->anim = 0;
            e->animFrame = *e->animTable;
            e->posX = e->homeX;
            e->posY = e->homeY + 0x100;
            e->posZ = e->homeZ;
        }
    }
}
