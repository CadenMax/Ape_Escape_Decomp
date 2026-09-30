#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s32, s32, s32);

void ZakoAI_Type42_AddBodyHitSphere_80140578(Zako *arg0) {
    u8 temp_v0;

    if (arg0->size != 0) {
        if (arg0->state != 7) {
            temp_v0 = arg0->unkDE;
            if (temp_v0 != 0) {
                arg0->unkDE = temp_v0 - 1;
                return;
            }
            if (Zako_PopHitResult_8005830C(arg0, 1) == 6) {
                arg0->unkDE = 0xA;
                return;
            }
            arg0->hit[1] = Zako_AddHitSphereNear_80058240(arg0, 0x96,
                (s16)(arg0->posX + ((arg0->dir.vx * 0x7D) >> 0xB)),
                (s16)(arg0->posY - 0xC8),
                (s16)(arg0->posZ + ((arg0->dir.vz * 0x7D) >> 0xB)),
                0, 0x100);
        }
    }
}
