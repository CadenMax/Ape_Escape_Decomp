#include "ctx.h"
#include "amusec1boss.h"

extern void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Type56Satellite *, s32);
extern void ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(Type56Satellite *);

void ZakoAI_Type56_SatelliteLaunch_8013DFF4(Type56Satellite *sat) {
    sat->state = 2;
    sat->timer = 0x46;
    ZakoAI_Type56_SatelliteSetAnim_8013D8F0(sat, 1);
    ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(sat);
}
