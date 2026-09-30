#include "ctx.h"
#include "amusec1boss.h"

extern s32 D_80140CF4_satelliteCount;
extern Type56Satellite D_80140A60_satellites[];

extern void ZakoAI_Type56_SatelliteExplode_8013E3B8(Type56Satellite *);

void ZakoAI_Type56_SatellitesExplodeAll_8013E730(void) {
    s32 i;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        if (D_80140A60_satellites[i].size != 0) {
            ZakoAI_Type56_SatelliteExplode_8013E3B8(&D_80140A60_satellites[i]);
        }
    }
}
