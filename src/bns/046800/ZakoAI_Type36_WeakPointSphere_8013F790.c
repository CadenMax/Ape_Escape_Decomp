#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type36_WeakPointSphere_8013F790(Zako *z) {
    u8 cooldown;

    if (z->state == 3) {
        return;
    }
    cooldown = z->unkDE;
    if (cooldown != 0) {
        z->unkDE = cooldown - 1;
        return;
    }
    if (Zako_PopHitResult_8005830C(z, 1) == 6) {
        z->unkDE = 0xA;
        return;
    }
    z->hit[1] = Zako_AddHitSphereNear_80058240(z, 0x96,
        (s16)(z->posX + ((z->dir.vx * 25) >> 9)),
        (s16)(z->posY - 0xBE),
        (s16)(z->posZ + ((z->dir.vz * 25) >> 9)),
        0, 0x100);
}
