#include "ctx.h"
#include "zako.h"

extern void Zako_SetTypeModel_80052058(Zako *arg0, s32 arg1);

void ZakoAI_Type3F_KnockbackBlink_8013F010(Zako *z) {
    u8 timer;
    s32 model;

    timer = z->unk8F;
    if (timer < 0x3D) {
        z->unk8F = timer + 1;
        model = 0x8E;

        if ((z->unk8F & 1) != 0) {
            model = 0x3F;
        }
    } else {
        model = 0x3F;
    }

    Zako_SetTypeModel_80052058(z, model);
}
