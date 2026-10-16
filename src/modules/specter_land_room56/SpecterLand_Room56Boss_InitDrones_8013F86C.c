#include "ctx.h"
#include "room56boss.h"

extern Room56BossDrone D_80144AA8_drones[2];

extern void SpecterLand_Room56Boss_BindPartModel_8013D000(s32, Room56BossDrone *, void *);
extern void SpecterLand_Room56Boss_SetDroneAnim_8013F75C(Room56BossDrone *, s32);

void SpecterLand_Room56Boss_InitDrones_8013F86C(void) {
    s32 i;
    Room56BossDrone *p;
    s32 a;
    s32 b;

    i = 0;
    p = D_80144AA8_drones;
    a = -0x3200;
    b = 0xBD2;
    do {
        SpecterLand_Room56Boss_BindPartModel_8013D000(8, p, &p->anims);
        SpecterLand_Room56Boss_SetDroneAnim_8013F75C(p, 0);
        p->vel.pad = i * 0x41C - 0x20E;
        p->state = 0;
        p->posX = (s16)(i * 0x41C - 0x20E);
        p->posY = a;
        p->posZ = b;
        p->timer = 0;
        i++;
        p++;
    } while (i < 2);
}
