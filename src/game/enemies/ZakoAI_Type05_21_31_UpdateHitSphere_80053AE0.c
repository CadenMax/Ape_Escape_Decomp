#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);

// ZakoAI types 0x05/0x21/0x31: radius 0xA0 hit sphere at posY-0x72; on result 6 makes a positive unkA8 negative and adds no sphere that frame
void ZakoAI_Type05_21_31_UpdateHitSphere_80053AE0(Zako *z) {
    s32 speed;

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        speed = z->unkA8;
        if (speed > 0) {
            z->unkA8 = -speed;
        }

        return;
    }

    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xA0, (s16)z->posX, (s16)(z->posY - 0x72), (s16)z->posZ, z->attack, z->collFlags);
}
