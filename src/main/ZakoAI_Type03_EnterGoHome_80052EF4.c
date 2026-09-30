#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AD[];
extern void Obj_Countdown_800558AC(Zako *, s32);

// ZakoAI type 0x03: enter state 5 (return home) with countdown D_800E78AD or 0x32
void ZakoAI_Type03_EnterGoHome_80052EF4(Zako *arg0) {
    s32 var;

    arg0->state = 5;
    arg0->anim = 0;
    arg0->animFrame = arg0->animTable[0];
    var = 0x32;
    if (D_800E78AD[0] != 0) {
        var = D_800E78AD[0];
    }
    Obj_Countdown_800558AC(arg0, var);
}
