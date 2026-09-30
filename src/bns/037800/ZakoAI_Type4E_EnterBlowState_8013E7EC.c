#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *, int);

void ZakoAI_Type4E_EnterBlowState_8013E7EC(Zako *z) {
    u16 r;

    z->state = 4;
    z->anim = 1;
    r = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = r;
    z->animFrame = z->animTable[2];
    Obj_Countdown_800558AC(z, (r >> 0xA) + 0x1E);
}
