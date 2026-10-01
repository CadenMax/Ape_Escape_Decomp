#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32, s32, s32);

void ZakoAI_Type0F_ResetWhenAway_8013E948(Zako *z) {
    u16 frame;

    if ((Player_WithinXZ_80057114(z->homeX, z->homeZ, 0xA00) == 0) && ((z->flags.w >> 2) & 1)) {
        z->state = 1;
        z->anim = 0;
        frame = *z->animTable;
        z->posX = z->homeX;
        z->posY = z->homeY + 0x100;
        z->posZ = z->homeZ;
        z->animFrame = frame;
    }
}
