#include "ctx.h"
#include "boxing.h"

static __inline__ void num_split(BoxingNumber *n, s16 v) {
    s16 i;

    if (v < 0) {
        v = -v;
    }

    n->val = v;

    for (i = 0; i < 4; i++) {
        n->d[i] = v / D_80135C3C_digitDivisors2[i];
        v = v % D_80135C3C_digitDivisors2[i];
    }
}

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135C3C_digitDivisors2[4] = { 1000, 100, 10, 1 };
s16 D_80135DD2_newRecordDelay = 0;
s16 D_80135DF0_gaugeNeedle = 0;
s16 D_80135DF4_newRecordBlink = 0;
s16 D_80135DF6_gaugeNeedleVel = 0;
s16 D_80135DF8_sessionMaxPower = 0;
s16 D_80135DFA_lastPunchPower = 0;
s16 D_80135DFC_lastPowerHoldTimer = 0;

void Boxing_ResetTrainingStats_8010DD78(void) {
    D_80135DFA_lastPunchPower = 0;
    D_80135DF8_sessionMaxPower = 0;
    D_80135DEE_gaugeTarget = 0;
    D_80135DF6_gaugeNeedleVel = 0;
    D_80135DF0_gaugeNeedle = 0;
    D_80135DFC_lastPowerHoldTimer = 0;
    D_80135DF2_gaugeHoldTimer = 0;
    D_80135DEC_trainingHits = 0;
    num_split(&D_80168CB0_lastPowerNum, 0);
    num_split(&D_80168AD8_hitsNum, D_80135DEC_trainingHits);
    // the best values go into the same lastPower/hits digit buffers, overwriting the two lines above
    num_split(&D_80168CB0_lastPowerNum, D_80135D5C_bestPunchPower >> 1);
    num_split(&D_80168AD8_hitsNum, D_80135D54_bestTrainingHits);
    D_80135DF4_newRecordBlink = 0;
    D_80135DD2_newRecordDelay = 0;
}
