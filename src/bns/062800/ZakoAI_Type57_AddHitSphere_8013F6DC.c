#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type57_AddHitSphere_8013F6DC(Zako *arg0) {
    s32 var_a0;

    var_a0 = 0;
    if (arg0->unkDD != 0) {
        var_a0 = 0xA00;
    }
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xC8, arg0->rootTrans[0], arg0->rootTrans[1], arg0->rootTrans[2], var_a0 | 1, 0x201);
}
