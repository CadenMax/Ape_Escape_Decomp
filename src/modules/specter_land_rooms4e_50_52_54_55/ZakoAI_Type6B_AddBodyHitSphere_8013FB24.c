#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type6B_AddBodyHitSphere_8013FB24(Zako *z) {
    u8 cooldown;
    u8 state;

    if (z->size == 0) {
        return;
    }

    state = z->state;
    if (state == 0xC) {
        return;
    }

    if (state == 0xD) {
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

    z->hit[1] = Zako_AddHitSphereNear_80058240(z, 0x118, (s16)z->posX, (s16)(z->posY - 0xC8), (s16)z->posZ, 0, 0x100);
}
