#include "ctx.h"
#include "zako.h"

extern void Zako_LoadModel_80052058(Zako *arg0, s32 arg1);

void ZakoAI_Type3F_KnockbackBlink_8013F010(Zako *arg0) {
    u8 temp;
    s32 var_a1;

    temp = arg0->unk8F;
    if (temp < 0x3D) {
        arg0->unk8F = temp + 1;
        var_a1 = 0x8E;
        if ((arg0->unk8F & 1) != 0) {
            var_a1 = 0x3F;
        }
    } else {
        var_a1 = 0x3F;
    }
    Zako_LoadModel_80052058(arg0, var_a1);
}
