#include "ctx.h"
#include "amusec1boss.h"

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Type56Satellite *sat) {
    s8 slot;

    slot = sat->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
        sat->loopSE = -1;
    }
}
