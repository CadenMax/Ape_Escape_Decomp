#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    char pad0[0xC];
    s16 anim3Start;                     // animTable[3].start
} Sub;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type0F_HitCheck_8013DA94(Zako *z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        z->anim = 3;
        z->animFrame = ((struct Sub *)z->animTable)->anim3Start;
        Obj_PlaySE_80055424(z, 0x51);
        return;
    }
    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x96, (s16)z->posX, (s16) (z->posY - (z->viewRadius >> 1)), (s16)z->posZ, z->attack, z->collFlags);
}
