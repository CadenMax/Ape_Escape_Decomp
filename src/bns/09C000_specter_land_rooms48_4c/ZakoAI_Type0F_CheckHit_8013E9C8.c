#include "ctx.h"
#include "zako.h"

typedef struct Sub8013E9C8 {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub8013E9C8;

extern s32 Zako_PopHitResult_8005830C(Zako *arg0, s32 arg1);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);
extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void ZakoAI_Type0F_CheckHit_8013E9C8(Zako *z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        z->anim = 3;
        z->animFrame = ((Sub8013E9C8 *)z->animTable)->anim3Start;
        Obj_PlaySE_80055424(z, 0x51);
    } else {
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x96, (s16)z->posX,
            (s16)(z->posY - ((s16)z->viewRadius >> 1)),
            (s16)z->posZ, z->attack, z->collFlags);
    }
}
