#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);

void ZakoAI_Type12_Rest_8013F9D4(Zako *z) {
    u16 rnd;

    z->state = 1;
    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;
    Obj_Countdown_800558AC(z, (rnd >> 9) + 0x40);
}
