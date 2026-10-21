#include "ctx.h"
#include "zako.h"

extern s32 D_80145D20_type1EPhase;
extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);

void ZakoAI_Type24_ArmTimer_80141A38(Zako *z) {
    u16 rnd;

    z->state = 2;

    if (D_80145D20_type1EPhase == 2) {
        rnd = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = rnd;
        Obj_Countdown_800558AC(z, (rnd >> 8) % 10);
    } else {
        rnd = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = rnd;
        Obj_Countdown_800558AC(z, rnd >> 11);
    }
}
