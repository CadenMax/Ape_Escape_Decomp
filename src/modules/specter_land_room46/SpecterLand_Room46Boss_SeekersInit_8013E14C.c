#include "ctx.h"
#include "room46boss.h"

extern Room46BossSeeker D_80141D20_seekers[];

extern void SpecterLand_BindModel_8013D440(s32 arg0, void *arg1, void *arg2);

void SpecterLand_Room46Boss_SeekersInit_8013E14C(void) {
    s32 i;
    Room46BossSeeker *p;

    i = 7;
    p = D_80141D20_seekers;
    do {
        SpecterLand_BindModel_8013D440(2, p, &p->anims);
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
