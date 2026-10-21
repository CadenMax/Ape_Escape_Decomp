#include "ctx.h"
#include "amusec1boss.h"

extern s32 D_80140CF8_nextSatellite;
extern s32 ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(Type56Satellite *arg0);
extern void ZakoAI_Type56_SatelliteLaunch_8013DFF4(Type56Satellite *arg0);

void ZakoAI_Type56_SatelliteCheckLaunch_8013E034(Type56Satellite *sat) {
    s32 ready;
    u8 delay;

    // SatellitesUpdate passes (sat, boss); the boss reaches AtLaunchAngle through a1
    ready = ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(sat);
    if (ready != 0) {
        D_80140CF8_nextSatellite = sat->id;
    }

    delay = sat->timer;
    if (delay != 0) {
        sat->timer = delay - 1;
        return;
    }

    if (ready != 0) {
        ZakoAI_Type56_SatelliteLaunch_8013DFF4(sat);
    }
}
