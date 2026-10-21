#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern void Zako_Kill_80051EB8(s32, s32);

s32 ZakoAI_Type4F_KillUnlessMountState1_8013EBE8(s32 z, Zako *thrower) {
    Zako *p;

    p = &D_800E6A20_zako[thrower->parent];
    if (p->state == 1 && p->life != 0) {
        return 0;
    }

    Zako_Kill_80051EB8(z, 0);
    return 1;
}
