#include "ctx.h"

typedef struct {
    s16 val;
    u8 dig[4];
} Num;

extern s16 D_800BCD38[4];
extern s16 D_800BCE50_bestTrainingHits;
extern s16 D_800BCE58_bestPunchPower;
extern s16 D_800BCECE;
extern s16 D_800BCEE8_trainingHits;
extern s16 D_800BCEEA;
extern s16 D_800BCEEC_gaugeNeedle;
extern s16 D_800BCEEE;
extern s16 D_800BCEF0;
extern s16 D_800BCEF2;
extern s16 D_800BCEF4_sessionMaxPower;
extern s16 D_800BCEF6_lastPunchPower;
extern s16 D_800BCEF8;
extern Num D_80168CB0[];
extern Num D_80168AD8[];

static __inline__ void num_split(Num *n, s16 v) {
    s16 i;

    if (v < 0) {
        v = -v;
    }
    n->val = v;
    for (i = 0; i < 4; i++) {
        n->dig[i] = v / D_800BCD38[i];
        v = v % D_800BCD38[i];
    }
}

void Boxing_ResetTrainingStats_8010DD78(void) {
    D_800BCEF6_lastPunchPower = 0;
    D_800BCEF4_sessionMaxPower = 0;
    D_800BCEEA = 0;
    D_800BCEF2 = 0;
    D_800BCEEC_gaugeNeedle = 0;
    D_800BCEF8 = 0;
    D_800BCEEE = 0;
    D_800BCEE8_trainingHits = 0;
    num_split(D_80168CB0, 0);
    num_split(D_80168AD8, D_800BCEE8_trainingHits);
    num_split(D_80168CB0, D_800BCE58_bestPunchPower >> 1);
    num_split(D_80168AD8, D_800BCE50_bestTrainingHits);
    D_800BCEF0 = 0;
    D_800BCECE = 0;
}
