#include "ctx.h"

typedef struct {
    s16 val;
    u8 dig[4];
} Num;

extern s16 D_80135C3C_digitDivisors2[4];
extern s16 D_80135D54_bestTrainingHits;
extern s16 D_80135D5C_bestPunchPower;
extern s16 D_80135DD2_newRecordDelay;
extern s16 D_80135DEC_trainingHits;
extern s16 D_80135DEE_gaugeTarget;
extern s16 D_80135DF0_gaugeNeedle;
extern s16 D_80135DF2_gaugeHoldTimer;
extern s16 D_80135DF4_newRecordBlink;
extern s16 D_80135DF6_gaugeNeedleVel;
extern s16 D_80135DF8_sessionMaxPower;
extern s16 D_80135DFA_lastPunchPower;
extern s16 D_80135DFC_lastPowerHoldTimer;
extern Num D_80168CB0_lastPowerNum[];
extern Num D_80168AD8_hitsNum[];

static __inline__ void num_split(Num *n, s16 v) {
    s16 i;

    if (v < 0) {
        v = -v;
    }

    n->val = v;

    for (i = 0; i < 4; i++) {
        n->dig[i] = v / D_80135C3C_digitDivisors2[i];
        v = v % D_80135C3C_digitDivisors2[i];
    }
}

void Boxing_ResetTrainingStats_8010DD78(void) {
    D_80135DFA_lastPunchPower = 0;
    D_80135DF8_sessionMaxPower = 0;
    D_80135DEE_gaugeTarget = 0;
    D_80135DF6_gaugeNeedleVel = 0;
    D_80135DF0_gaugeNeedle = 0;
    D_80135DFC_lastPowerHoldTimer = 0;
    D_80135DF2_gaugeHoldTimer = 0;
    D_80135DEC_trainingHits = 0;
    num_split(D_80168CB0_lastPowerNum, 0);
    num_split(D_80168AD8_hitsNum, D_80135DEC_trainingHits);
    // the best values go into the same lastPower/hits digit buffers, overwriting the two lines above
    num_split(D_80168CB0_lastPowerNum, D_80135D5C_bestPunchPower >> 1);
    num_split(D_80168AD8_hitsNum, D_80135D54_bestTrainingHits);
    D_80135DF4_newRecordBlink = 0;
    D_80135DD2_newRecordDelay = 0;
}
