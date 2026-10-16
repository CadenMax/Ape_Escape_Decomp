#include "ctx.h"
#include "amusec1boss.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(Type56Satellite *sat) {
    if (sat->loopSE == -1) {
        sat->loopSE = Sound_AddLoopEntry_8008850C(0x70AF, 0x1000, &sat->posX);
    }
}
