#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type36_WeakPointSphere_8013F790(Zako *arg0) {
    u8 temp;

    if (arg0->state == 3) {
        return;
    }
    temp = arg0->unkDE;
    if (temp != 0) {
        arg0->unkDE = temp - 1;
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 1) == 6) {
        arg0->unkDE = 0xA;
        return;
    }
    arg0->hit[1] = Zako_AddHitSphereNear_80058240(arg0, 0x96,
        (s16)(arg0->posX + ((arg0->dir.vx * 25) >> 9)),
        (s16)(arg0->posY - 0xBE),
        (s16)(arg0->posZ + ((arg0->dir.vz * 25) >> 9)),
        0, 0x100);
}
