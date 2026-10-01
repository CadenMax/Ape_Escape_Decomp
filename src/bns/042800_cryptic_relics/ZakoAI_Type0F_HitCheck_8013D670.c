#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D670Sub {
    char pad0[0xC];
    u16 unkC;
} Unk8013D670Sub;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type0F_HitCheck_8013D670(Zako *self) {
    if (Zako_PopHitResult_8005830C(self, 0) == 6) {
        self->state = 4;
        self->anim = 3;
        self->animFrame = ((Unk8013D670Sub *)self->animTable)->unkC;
        Obj_PlaySE_80055424(self, 0x51);
        return;
    }
    self->hit[0] = Zako_AddHitSphereNear_80058240(self, 0x96, (s16)self->posX,
                                (s16)(self->posY - ((s16)self->viewRadius >> 1)),
                                (s16)self->posZ, self->attack, self->collFlags);
}
