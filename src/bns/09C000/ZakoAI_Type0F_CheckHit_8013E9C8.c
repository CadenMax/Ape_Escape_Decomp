#include "ctx.h"
#include "zako.h"

typedef struct Sub8013E9C8 {
    char pad0[0xC];
    u16 unkC;
} Sub8013E9C8;

extern s32 Zako_PopHitResult_8005830C(Zako *arg0, s32 arg1);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);
extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void ZakoAI_Type0F_CheckHit_8013E9C8(Zako *arg0) {
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        arg0->state = 4;
        arg0->anim = 3;
        arg0->animFrame = ((Sub8013E9C8 *)arg0->animTable)->unkC;
        Obj_PlaySE_80055424(arg0, 0x51);
    } else {
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x96, (s16)arg0->posX,
            (s16)(arg0->posY - ((s16)arg0->viewRadius >> 1)),
            (s16)arg0->posZ, arg0->attack, arg0->collFlags);
    }
}
