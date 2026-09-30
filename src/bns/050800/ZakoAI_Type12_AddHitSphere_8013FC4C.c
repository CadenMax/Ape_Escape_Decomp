#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(void *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type12_AddHitSphere_8013FC4C(Zako *arg0) {
    if (!(arg0->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            arg0->flags.w |= 1;
            return;
        }
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xC8, (s16)arg0->posX, (s16)(arg0->posY - 0xD7), (s16)arg0->posZ, 0x401, 0x202);
    }
}
