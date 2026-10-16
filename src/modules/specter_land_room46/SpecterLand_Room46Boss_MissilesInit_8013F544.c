#include "ctx.h"
#include "room46boss.h"

extern Room46BossMissile D_801418A0_missiles[8];

extern void SpecterLand_BindModel_8013D440(s32, Room46BossMissile *, Room46BossAnimRange **);

void SpecterLand_Room46Boss_MissilesInit_8013F544(void) {
    Room46BossMissile *p;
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
