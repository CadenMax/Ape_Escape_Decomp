#include "ctx.h"
#include "ski.h"

extern SkiTime D_80179D68_fastestLapTimes[];
extern SkiTime D_80179C18_record2Times[];
extern SkiTime D_80179C38_recordTimes[];
extern s16 D_801404D8_fastestLapHolders[3];
extern s16 D_801404E8_record2Holders[3];
extern s16 D_801404FC_recordTimeHolders[3];
extern s16 D_801404D0_courseRanks[3];
extern u16 D_8014040C_options;

void Ski_ResetRecords_8012353C(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        D_80179D68_fastestLapTimes[i].seconds = 0x3E8;
        D_80179D68_fastestLapTimes[i].ticks = 0;
        D_801404D8_fastestLapHolders[i] = i % 5;
        D_80179C18_record2Times[i] = D_80179D68_fastestLapTimes[i];
        D_801404E8_record2Holders[i] = D_801404D8_fastestLapHolders[i];
        D_80179C38_recordTimes[i].seconds = 0x3E8;
        D_80179C38_recordTimes[i].ticks = 0;
        D_801404FC_recordTimeHolders[i] = (i + 3) % 5;
        D_801404D0_courseRanks[i] = 0xC;
    }

    D_8014040C_options &= 0xBFFF;
}
