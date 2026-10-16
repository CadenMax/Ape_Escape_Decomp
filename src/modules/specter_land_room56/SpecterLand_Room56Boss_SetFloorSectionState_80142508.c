#include "ctx.h"
#include "room56boss.h"

extern Room56BossFloorSection D_80145430_floorSections[];

void SpecterLand_Room56Boss_SetFloorSectionState_80142508(s32 idx, s8 state) {
    Room56BossFloorSection *p;
    p = D_80145430_floorSections + idx;
    p->state = state;
}
