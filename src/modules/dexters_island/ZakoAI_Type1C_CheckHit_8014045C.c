#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type1C_CheckHit_8014045C(Zako *z) {
    u32 kind;

    kind = z->contact >> 0x1C;
    if ((kind == 0xB) || (kind == 1) || (Zako_PopHitResult_8005830C(z, 0) == 6)) {
        z->state = 3;
        Zako_DisableCollision_80051E54(z);
    }

    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x190, (s16)z->posX, (s16) (z->posY - 0x190), (s16)z->posZ, 0xA01, 0x200);
}
