#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_FireShot_8013D0D0(Zako *z) {
    if (((z->flags.w >> 2) & 1) == 0) {
        if ((z->anim == 2) &&
            (z->animFrame == z->animTable[z->anim * 2] + 7)) {
            z->velX = (z->dir.vx * 15) >> 11;
            z->velY = (z->dir.vy * 15) >> 11;
            z->velZ = (z->dir.vz * 15) >> 11;
            z->unkBC = z->posX + (z->velX * 2);
            z->unkBE = z->posY + (z->velY * 2);
            z->unkC0 = z->posZ + (z->velZ * 2);
            Obj_PlaySE_80055424(z, 0x4D);
            z->unk8F = 1;
            z->flags.w |= 1;
        }
    }
}
