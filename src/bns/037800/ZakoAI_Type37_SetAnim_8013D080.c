#include "ctx.h"
#include "zako.h"

extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);

void ZakoAI_Type37_SetAnim_8013D080(Zako *arg0, s16 arg1) {
    s16 var_v0;

    Zako_SetStateAnim_80056E70(arg0, 2, arg1);
    if (arg1 == 5) {
        arg0->viewRadius = -0xA0;
        var_v0 = 0x78;
        goto block_4;
    }
    if (arg1 == 1) {
        arg0->viewRadius = -0x14A;
        var_v0 = 0xA0;
block_4:
        arg0->radius = var_v0;
    }
}
