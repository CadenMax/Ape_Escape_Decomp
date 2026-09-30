#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);

// ZakoAI type 0x05: hit-sphere at posY-0x72; on result 6 reverses unkA8
void ZakoAI_Type05_UpdateHitSphere_80053AE0(Zako *arg0) {
    s32 temp;

    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        temp = arg0->unkA8;
        if (temp > 0) {
            arg0->unkA8 = -temp;
        }
        return;
    }
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xA0, (s16)arg0->posX, (s16)(arg0->posY - 0x72), (s16)arg0->posZ, arg0->attack, arg0->collFlags);
}
