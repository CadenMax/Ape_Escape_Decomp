#include "ctx.h"
#include "finalget.h"

extern FinalGetOrb D_80142940_orbs[4];

void FinalGet_OrbsClear_8013FFFC(void) {
    s32 i;
    FinalGetOrb *p;

    i = 3;
    p = D_80142940_orbs;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
