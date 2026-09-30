#include "ctx.h"
#include "zako.h"

extern s32 D_80145D20_type1EPhase;
extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);

void ZakoAI_Type24_ArmTimer_80141A38(Zako *arg0) {
    u16 temp;

    arg0->state = 2;
    if (D_80145D20_type1EPhase == 2) {
        temp = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = temp;
        Obj_Countdown_800558AC(arg0, (temp >> 8) % 10);
    } else {
        temp = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = temp;
        Obj_Countdown_800558AC(arg0, temp >> 11);
    }
}
