#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // Zako animTable entry start frame
    u16 end;                            // Zako animTable entry end frame
} AnimEntry;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0D_FireShot_801422E8(Zako *z) {
    if (((z->flags.w >> 2) & 1) == 0) {
        if ((z->anim == 2) &&
            (z->animFrame == ((AnimEntry *) z->animTable)[z->anim].start + 7)) {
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
