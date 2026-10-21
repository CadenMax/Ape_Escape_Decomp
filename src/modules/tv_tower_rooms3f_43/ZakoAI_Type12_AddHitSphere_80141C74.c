#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(void *arg0, s32 arg1);
extern s32 Zako_AddHitSphereNear_80058240(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void ZakoAI_Type12_AddHitSphere_80141C74(Zako *z) {
    if (!(z->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            z->flags.w |= 1;
            return;
        }

        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, (s16)z->posX, (s16)z->posY, (s16)z->posZ, 0x401, 0x202);
    }
}
