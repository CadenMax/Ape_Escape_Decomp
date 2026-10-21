#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type0B_AddFrontHitSphere_8013D430(Zako *obj) {
    u8 temp;

    temp = obj->unk8F;
    if (temp != 0) {
        obj->unk8F = temp - 1;
        return;
    }

    if (Zako_PopHitResult_8005830C(obj, 0) == 6) {
        obj->unk8F = 0xA;
        return;
    }

    obj->hit[0] = Zako_AddHitSphere_8005815C(obj, 0xC8,
                               obj->posX + ((obj->dir.vx * 175) >> 11),
                               obj->posY - 0xFA,
                               obj->posZ + ((obj->dir.vz * 175) >> 11),
                               0, 0x101);
}
