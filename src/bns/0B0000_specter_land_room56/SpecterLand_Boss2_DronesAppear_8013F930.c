#include "ctx.h"
#include "specterboss2.h"
extern Boss2Drone D_80144AA8_drones[2];
void SpecterLand_Boss2_DronesAppear_8013F930(void) {
    s32 i;
    Boss2Drone *p = D_80144AA8_drones;
    for (i = 0; i < 2; i++, p++) {
        p->state = 1;
        p->timer = 0;
    }
}
