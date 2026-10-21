#include "ctx.h"
#include "amusec1boss.h"

extern Type56Satellite D_80140A60_satellites[];
extern s32 D_80140CF4_satelliteCount;
extern s32 D_80140CF8_nextSatellite;

void ZakoAI_Type56_SatelliteLaunchNext_8013E310(s32 satelliteId) {
    s32 id;
    s32 idx;
    s32 last;
    s32 cnt;
    Type56Satellite *p;

    id = satelliteId & 0xFF;
    idx = D_80140CF8_nextSatellite;
    last = D_80140CF4_satelliteCount - 1;
    if (id == last) {
        return;
    }

    if (id >= idx) {
        idx = id + 1;
    }

    cnt = last;
    while (id < cnt) {
        p = &D_80140A60_satellites[idx];
        if (p->size != 0 && p->state == 1) {
            p->timer = 0;
            return;
        }

        idx++;
        if (idx >= D_80140CF4_satelliteCount) {
            idx = id + 1;
        }

        cnt--;
    }
}
