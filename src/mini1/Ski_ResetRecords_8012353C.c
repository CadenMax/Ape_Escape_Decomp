#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
} P;

extern P D_80179D68_record1Times[];
extern P D_80179C18_record2Times[];
extern P D_80179C38_record3Times[];
extern s16 D_800BCFA0_record1Holders[3];
extern s16 D_800BCFB0_record2Holders[3];
extern s16 D_800BCFC4_record3Holders[3];
extern s16 D_800BCF98_courseRanks[3];
extern u16 D_800BCED4_options;

void Ski_ResetRecords_8012353C(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        D_80179D68_record1Times[i].x = 0x3E8;
        D_80179D68_record1Times[i].y = 0;
        D_800BCFA0_record1Holders[i] = i % 5;
        D_80179C18_record2Times[i] = D_80179D68_record1Times[i];
        D_800BCFB0_record2Holders[i] = D_800BCFA0_record1Holders[i];
        D_80179C38_record3Times[i].x = 0x3E8;
        D_80179C38_record3Times[i].y = 0;
        D_800BCFC4_record3Holders[i] = (i + 3) % 5;
        D_800BCF98_courseRanks[i] = 0xC;
    }
    D_800BCED4_options &= 0xBFFF;
}
