#include "ctx.h"
#include "room53boss.h"

extern Room53BossLockOn D_80140D00_lockOns[4];

void SpecterLand_Room53Boss_ClearLockOns_8013E8C0(void) {
    s32 i;
    Room53BossLockOn *p;

    i = 3;
    p = D_80140D00_lockOns;
    do {
        p->active = 0;
        i--;
        p++;
    } while (i >= 0);
}
