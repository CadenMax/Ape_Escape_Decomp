#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type1C_CheckHit_8014045C(Zako *arg0) {
    u32 temp;

    temp = arg0->contact >> 0x1C;
    if ((temp == 0xB) || (temp == 1) || (Zako_PopHitResult_8005830C(arg0, 0) == 6)) {
        arg0->state = 3;
        Zako_DisableCollision_80051E54(arg0);
    }
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x190, (s16)arg0->posX, (s16) (arg0->posY - 0x190), (s16)arg0->posZ, 0xA01, 0x200);
}
