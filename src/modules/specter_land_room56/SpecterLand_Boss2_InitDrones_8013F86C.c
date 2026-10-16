#include "ctx.h"
#include "specterboss2.h"

extern Boss2Drone D_80144AA8_drones[2];

extern void SpecterLand_Boss2_BindPartModel_8013D000(s32, Boss2Drone *, void *);
extern void SpecterLand_Boss2_SetDroneAnim_8013F75C(Boss2Drone *, s32);

void SpecterLand_Boss2_InitDrones_8013F86C(void) {
    s32 i;
    Boss2Drone *p;
    s32 a;
    s32 b;

    i = 0;
    p = D_80144AA8_drones;
    a = -0x3200;
    b = 0xBD2;
    do {
        SpecterLand_Boss2_BindPartModel_8013D000(8, p, &p->anims);
        SpecterLand_Boss2_SetDroneAnim_8013F75C(p, 0);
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
