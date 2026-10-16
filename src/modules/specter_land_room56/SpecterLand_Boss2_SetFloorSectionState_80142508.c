#include "ctx.h"
#include "specterboss2.h"

extern Boss2FloorSection D_80145430_floorSections[];

void SpecterLand_Boss2_SetFloorSectionState_80142508(s32 idx, s8 state) {
    Boss2FloorSection *p;
    p = D_80145430_floorSections + idx;
    p->state = state;
}
