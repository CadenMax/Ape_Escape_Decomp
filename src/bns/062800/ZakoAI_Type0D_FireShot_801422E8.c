#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
} AnimEntry;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_FireShot_801422E8(Zako *arg0) {
    if (((arg0->flags.w >> 2) & 1) == 0) {
        if ((arg0->anim == 2) &&
            (arg0->animFrame == ((AnimEntry *) arg0->animTable)[arg0->anim].unk0 + 7)) {
            arg0->velX = (arg0->dir.vx * 15) >> 11;
            arg0->velY = (arg0->dir.vy * 15) >> 11;
            arg0->velZ = (arg0->dir.vz * 15) >> 11;
            arg0->unkBC = arg0->posX + (arg0->velX * 2);
            arg0->unkBE = arg0->posY + (arg0->velY * 2);
            arg0->unkC0 = arg0->posZ + (arg0->velZ * 2);
            Obj_PlaySE_80055424(arg0, 0x4D);
            arg0->unk8F = 1;
            arg0->flags.w |= 1;
        }
    }
}
