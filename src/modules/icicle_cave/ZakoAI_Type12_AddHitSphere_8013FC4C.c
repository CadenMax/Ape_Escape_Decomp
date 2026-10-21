#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(void *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type12_AddHitSphere_8013FC4C(Zako *z) {
    if (!(z->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            z->flags.w |= 1;
            return;
        }

        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, (s16)z->posX, (s16)(z->posY - 0xD7), (s16)z->posZ, 0x401, 0x202);
    }
}
