#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossMissile D_801418A0_missiles[8];

extern void SpecterLand_BindModel_8013D440(s32, B1BossMissile *, B1BossAnimRange **);

void SpecterLand_BossMissilesInit_8013F544(void) {
    B1BossMissile *p;
    s32 i;

    i = 0;
    p = D_801418A0_missiles;
    do {
        SpecterLand_BindModel_8013D440(1, p, &p->anims);
        p->active = 0;
        i++;
        p++;
    } while (i < 8);
}
