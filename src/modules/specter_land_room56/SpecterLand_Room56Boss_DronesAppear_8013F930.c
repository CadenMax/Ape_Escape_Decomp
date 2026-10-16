#include "ctx.h"
#include "room56boss.h"
extern Room56BossDrone D_80144AA8_drones[2];
void SpecterLand_Room56Boss_DronesAppear_8013F930(void) {
    s32 i;
    Room56BossDrone *p = D_80144AA8_drones;
    for (i = 0; i < 2; i++, p++) {
        p->state = 1;
        p->timer = 0;
    }
}
