#include "ctx.h"
#include "amusec1boss.h"

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

void ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(Type56Satellite *sat) {
    sat->size = 0;

    if (sat->hasColl != 0) {
        Collision_Remove_80072078(&sat->posX);
        Target_Remove_8007CE24(sat->rootTrans);
        sat->hasColl = 0;
        sat->contact = 0;
    }
}
