#include "ctx.h"
#include "finalget.h"

extern FinalGetShockwave D_801427A0_shockwave[1];

void FinalGet_ShockwaveClear_8013E020(void) {
    FinalGetShockwave *p;
    s32 i;

    i = 0;
    p = D_801427A0_shockwave;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
