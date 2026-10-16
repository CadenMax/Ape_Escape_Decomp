#include "ctx.h"
#include "finalget.h"

extern FinalGetChargeLine D_801427C0_chargeLines[32];

void FinalGet_ChargeLinesClear_8013EE9C(void) {
    s32 i;
    FinalGetChargeLine *p;

    i = 0x1F;
    p = D_801427C0_chargeLines;
    do {
        p->life = 0;
        i--;
        p++;
    } while (i >= 0);
}
