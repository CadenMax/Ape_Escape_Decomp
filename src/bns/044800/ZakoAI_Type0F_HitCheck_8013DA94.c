#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    char pad0[0xC];
    /* 0xC */ s16 unkC;
} Sub;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type0F_HitCheck_8013DA94(Zako *arg0) {
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        arg0->state = 4;
        arg0->anim = 3;
        arg0->animFrame = ((struct Sub *)arg0->animTable)->unkC;
        Obj_PlaySE_80055424(arg0, 0x51);
        return;
    }
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x96, (s16)arg0->posX, (s16) (arg0->posY - (arg0->viewRadius >> 1)), (s16)arg0->posZ, arg0->attack, arg0->collFlags);
}
