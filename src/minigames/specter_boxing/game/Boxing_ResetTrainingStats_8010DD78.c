#include "ctx.h"

typedef struct {
    s16 val;
    u8 dig[4];
} Num;

extern s16 D_800BCD38_digitDivisors2[4];
extern s16 D_800BCE50_bestTrainingHits;
extern s16 D_800BCE58_bestPunchPower;
extern s16 D_800BCECE_newRecordDelay;
extern s16 D_800BCEE8_trainingHits;
extern s16 D_800BCEEA_gaugeTarget;
extern s16 D_800BCEEC_gaugeNeedle;
extern s16 D_800BCEEE_gaugeHoldTimer;
extern s16 D_800BCEF0_newRecordBlink;
extern s16 D_800BCEF2_gaugeNeedleVel;
extern s16 D_800BCEF4_sessionMaxPower;
extern s16 D_800BCEF6_lastPunchPower;
extern s16 D_800BCEF8_lastPowerHoldTimer;
extern Num D_80168CB0_lastPowerNum[];
extern Num D_80168AD8_hitsNum[];

static __inline__ void num_split(Num *n, s16 v) {
    s16 i;

    if (v < 0) {
        v = -v;
    }
    n->val = v;
    for (i = 0; i < 4; i++) {
        n->dig[i] = v / D_800BCD38_digitDivisors2[i];
        v = v % D_800BCD38_digitDivisors2[i];
    }
}

void Boxing_ResetTrainingStats_8010DD78(void) {
    D_800BCEF6_lastPunchPower = 0;
    D_800BCEF4_sessionMaxPower = 0;
    D_800BCEEA_gaugeTarget = 0;
    D_800BCEF2_gaugeNeedleVel = 0;
    D_800BCEEC_gaugeNeedle = 0;
    D_800BCEF8_lastPowerHoldTimer = 0;
    D_800BCEEE_gaugeHoldTimer = 0;
    D_800BCEE8_trainingHits = 0;
    num_split(D_80168CB0_lastPowerNum, 0);
    num_split(D_80168AD8_hitsNum, D_800BCEE8_trainingHits);
    num_split(D_80168CB0_lastPowerNum, D_800BCE58_bestPunchPower >> 1);
    num_split(D_80168AD8_hitsNum, D_800BCE50_bestTrainingHits);
    D_800BCEF0_newRecordBlink = 0;
    D_800BCECE_newRecordDelay = 0;
}
