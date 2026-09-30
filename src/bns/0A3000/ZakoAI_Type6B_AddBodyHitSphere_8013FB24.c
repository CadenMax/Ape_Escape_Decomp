#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type6B_AddBodyHitSphere_8013FB24(Zako *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    if (arg0->size == 0) {
        return;
    }
    temp_v1 = arg0->state;
    if (temp_v1 == 0xC) {
        return;
    }
    if (temp_v1 == 0xD) {
        return;
    }
    temp_v0 = arg0->unkDE;
    if (temp_v0 != 0) {
        arg0->unkDE = temp_v0 - 1;
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 1) == 6) {
        arg0->unkDE = 0xA;
        return;
    }
    arg0->hit[1] = Zako_AddHitSphereNear_80058240(arg0, 0x118, (s16)arg0->posX, (s16)(arg0->posY - 0xC8), (s16)arg0->posZ, 0, 0x100);
}
