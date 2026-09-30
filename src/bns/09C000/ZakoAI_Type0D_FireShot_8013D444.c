#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_FireShot_8013D444(Zako *arg0) {
    if (!((arg0->flags.w >> 2) & 1)) {
        if ((arg0->anim == 2) && (arg0->animFrame == arg0->animTable[arg0->anim * 2] + 7)) {
            arg0->velX = (s16) ((arg0->dir.vx * 15) >> 11);
            arg0->velY = (s16) ((arg0->dir.vy * 15) >> 11);
            arg0->velZ = (s16) ((arg0->dir.vz * 15) >> 11);
            arg0->unkBC = (s16) (arg0->posX + (arg0->velX * 2));
            arg0->unkBE = (s16) (arg0->posY + (arg0->velY * 2));
            arg0->unkC0 = (s16) (arg0->posZ + (arg0->velZ * 2));
            Obj_PlaySE_80055424(arg0, 0x4D);
            arg0->unk8F = 1;
            arg0->flags.w |= 1;
        }
    }
}
