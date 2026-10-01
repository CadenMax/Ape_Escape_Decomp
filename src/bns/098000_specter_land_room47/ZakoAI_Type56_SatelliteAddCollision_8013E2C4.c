#include "ctx.h"
#include "amusec1boss.h"

extern void Collision_Set_80071EA4(int, void *, void *);
extern void Target_Add_8007CDE8(void *);

void ZakoAI_Type56_SatelliteAddCollision_8013E2C4(Type56Satellite *sat) {
    if (sat->hasColl == 0) {
        Collision_Set_80071EA4(4, &sat->posX, sat);
        Target_Add_8007CDE8(&sat->rootTrans);
        sat->hasColl = 1;
    }
}
