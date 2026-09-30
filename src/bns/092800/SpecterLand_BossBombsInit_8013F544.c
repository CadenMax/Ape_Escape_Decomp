#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossBomb D_801418A0_bombs[8];

extern void SpecterLand_BindModel_8013D440(s32, B1BossBomb *, B1BossAnimRange **);

void SpecterLand_BossBombsInit_8013F544(void) {
    B1BossBomb *p;
    s32 i;

    i = 0;
    p = D_801418A0_bombs;
    do {
        SpecterLand_BindModel_8013D440(1, p, &p->anims);
        p->active = 0;
        i++;
        p++;
    } while (i < 8);
}
