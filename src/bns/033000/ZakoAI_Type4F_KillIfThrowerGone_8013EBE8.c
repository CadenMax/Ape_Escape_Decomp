#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern void Zako_Kill_80051EB8(s32, s32);

s32 ZakoAI_Type4F_KillIfThrowerGone_8013EBE8(s32 arg0, Zako *arg1) {
    Zako *p;

    p = &D_800E6A20_zako[arg1->parent];
    if (p->state == 1 && p->life != 0) {
        return 0;
    }
    Zako_Kill_80051EB8(arg0, 0);
    return 1;
}
