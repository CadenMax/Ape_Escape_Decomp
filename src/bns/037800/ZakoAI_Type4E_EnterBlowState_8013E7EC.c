#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *, int);

void ZakoAI_Type4E_EnterBlowState_8013E7EC(Zako *arg0) {
    u16 temp;

    arg0->state = 4;
    arg0->anim = 1;
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    arg0->animFrame = arg0->animTable[2];
    Obj_Countdown_800558AC(arg0, (temp >> 0xA) + 0x1E);
}
