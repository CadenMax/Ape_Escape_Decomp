#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s32, s32, s32);

void ZakoAI_Type42_AddBodyHitSphere_80140578(Zako *z) {
    u8 cooldown;

    if (z->size != 0) {
        if (z->state != 7) {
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
                (s16)(z->posX + ((z->dir.vx * 0x7D) >> 0xB)),
                (s16)(z->posY - 0xC8),
                (s16)(z->posZ + ((z->dir.vz * 0x7D) >> 0xB)),
                0, 0x100);
        }
    }
}
