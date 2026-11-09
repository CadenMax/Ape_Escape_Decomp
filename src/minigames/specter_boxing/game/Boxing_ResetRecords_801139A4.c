#include "ctx.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_8012EE70_startRoster[] = { 0, 1, 3, 11, 19, 0 };

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135D18_rosterCount = 0;
s16 D_80135D54_bestTrainingHits = 0;
s16 D_80135D5C_bestPunchPower = 0;
s16 D_80135E50_bestKoTimes[20] = { 0 };
s16 D_80135E78_roster[20] = { 0 };

void Boxing_ResetRecords_801139A4(void) {
    s16 i;

    D_80135D18_rosterCount = 5;
    for (i = 0; i < D_80135D18_rosterCount; i++) {
        D_80135E78_roster[i] = D_8012EE70_startRoster[i];
        D_80135E50_bestKoTimes[i] = 0x400;
    }

    for (; i < 20; i++) {
        D_80135E78_roster[i] = 0;
        D_80135E50_bestKoTimes[i] = 0x400;
    }

    D_80135D5C_bestPunchPower = 2000;
    D_80135D54_bestTrainingHits = 50;
}
