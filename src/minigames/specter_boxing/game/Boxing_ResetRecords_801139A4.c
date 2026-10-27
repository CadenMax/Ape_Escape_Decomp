#include "ctx.h"
#include "boxing.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s16 D_8012EE70_startRoster[];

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
