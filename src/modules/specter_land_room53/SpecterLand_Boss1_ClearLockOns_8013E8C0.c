#include "ctx.h"
#include "specterboss1.h"

extern Boss1LockOn D_80140D00_lockOns[4];

void SpecterLand_Boss1_ClearLockOns_8013E8C0(void) {
    s32 i;
    Boss1LockOn *p;

    i = 3;
    p = D_80140D00_lockOns;
    do {
        p->active = 0;
        i--;
        p++;
    } while (i >= 0);
}
