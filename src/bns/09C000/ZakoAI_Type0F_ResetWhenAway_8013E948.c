#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32, s32, s32);

void ZakoAI_Type0F_ResetWhenAway_8013E948(Zako *arg0) {
    u16 temp;

    if ((Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0xA00) == 0) && ((arg0->flags.w >> 2) & 1)) {
        arg0->state = 1;
        arg0->anim = 0;
        temp = *arg0->animTable;
        arg0->posX = arg0->homeX;
        arg0->posY = arg0->homeY + 0x100;
        arg0->posZ = arg0->homeZ;
        arg0->animFrame = temp;
    }
}
