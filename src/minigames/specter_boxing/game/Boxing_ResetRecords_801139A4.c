#include "ctx.h"

extern s16 D_800BCE14_rosterCount;
extern s16 D_800BCE58_bestPunchPower;
extern s16 D_800BCE50_bestTrainingHits;
extern s16 D_80135E78_roster[];
extern s16 D_8012EE70_startRoster[];
extern s16 D_80135E50_bestKoTimes[];

void Boxing_ResetRecords_801139A4(void) {
    s16 i;

    D_800BCE14_rosterCount = 5;
    for (i = 0; i < D_800BCE14_rosterCount; i++) {
        D_80135E78_roster[i] = D_8012EE70_startRoster[i];
        D_80135E50_bestKoTimes[i] = 0x400;
    }

    for (; i < 20; i++) {
        D_80135E78_roster[i] = 0;
        D_80135E50_bestKoTimes[i] = 0x400;
    }
    D_800BCE58_bestPunchPower = 2000;
    D_800BCE50_bestTrainingHits = 50;
}
