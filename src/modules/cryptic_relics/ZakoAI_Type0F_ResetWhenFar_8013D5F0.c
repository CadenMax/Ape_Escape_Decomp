#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 r);

void ZakoAI_Type0F_ResetWhenFar_8013D5F0(Zako *z) {
    if ((Player_WithinXZ_80057114(z->homeX, z->homeZ, 0xA00) == 0) && (((z->flags.w >> 2) & 1) != 0)) {
        z->state = 1;
        z->anim = 0;
        z->animFrame = *z->animTable;
        z->posX = z->homeX;
        z->posY = z->homeY + 0x100;
        z->posZ = z->homeZ;
    }
}
