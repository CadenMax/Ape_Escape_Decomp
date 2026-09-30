#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);

void ZakoAI_Type12_Rest_8013F9D4(Zako *arg0) {
    u16 temp;

    arg0->state = 1;
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    Obj_Countdown_800558AC(arg0, (temp >> 9) + 0x40);
}
