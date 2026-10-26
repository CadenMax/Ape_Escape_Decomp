#include "ctx.h"
#include "boxing.h"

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
extern BoxingNumber D_80168CB0_lastPowerNum[];
extern BoxingNumber D_80168AD8_hitsNum[];
extern BoxingNumber D_801687C0_bestPowerNum[];
extern BoxingNumber D_80168E88_bestHitsNum[];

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

void Boxing_UpdateTrainingMeter_8010E4B4(void) {
    s16 d;
    s16 s;
    s16 t;

    if (D_80135DF2_gaugeHoldTimer != 0) {
        D_80135DF2_gaugeHoldTimer--;
    } else {
        t = D_80135DEE_gaugeTarget - 4;
        D_80135DEE_gaugeTarget = t - (D_80135DEE_gaugeTarget >> 3);
        if (D_80135DEE_gaugeTarget < 0) {
            D_80135DEE_gaugeTarget = 0;
        }
    }

    d = D_80135DEE_gaugeTarget - D_80135DF0_gaugeNeedle;
    if (d >= 0) {
        s = ((d + 15) >> 3) + 8;
        if (s > 0x80) {
            s = 0x80;
        }

        if (s < 0x20) {
            s = 0x20;
        }
    } else {
        s = (d >> 3) - 8;
        if (s < -0x80) {
            s = -0x80;
        }

        if (s > -0x20) {
            s = -0x20;
        }
    }

    t = D_80135DF6_gaugeNeedleVel + s;
    D_80135DF6_gaugeNeedleVel = t - (t >> 3);
    if ((u16)(D_80135DEE_gaugeTarget - D_80135DF0_gaugeNeedle + 0x20) < 0x42 && (u16)(D_80135DF6_gaugeNeedleVel + 0x20) < 0x42) {
        D_80135DF6_gaugeNeedleVel = 0;
        D_80135DF0_gaugeNeedle = D_80135DEE_gaugeTarget;
    } else {
        D_80135DF0_gaugeNeedle += D_80135DF6_gaugeNeedleVel;
    }

    if (D_80135DF0_gaugeNeedle > D_80135DF8_sessionMaxPower) {
        D_80135DF8_sessionMaxPower = D_80135DF0_gaugeNeedle;
    }

    if (D_80135DF0_gaugeNeedle > D_80135DFA_lastPunchPower && D_80135DF2_gaugeHoldTimer != 0) {
        D_80135DFA_lastPunchPower = D_80135DF0_gaugeNeedle;
        D_80135DFC_lastPowerHoldTimer = 0x5A;
    }

    if (D_80135DFC_lastPowerHoldTimer != 0) {
        D_80135DFC_lastPowerHoldTimer--;
    } else {
        D_80135DFA_lastPunchPower = D_80135DF0_gaugeNeedle;
    }

    if (D_80135DF8_sessionMaxPower > D_80135D5C_bestPunchPower) {
        D_80135D5C_bestPunchPower = D_80135DF8_sessionMaxPower;
        D_80135DD2_newRecordDelay = 2;
    }

    if (D_80135DD2_newRecordDelay != 0) {
        if (--D_80135DD2_newRecordDelay == 0) {
            D_80135DF4_newRecordBlink = 0x80;
        }
    }

    if (D_80135DF4_newRecordBlink != 0) {
        D_80135DF4_newRecordBlink--;
    }

    num_split(D_80168CB0_lastPowerNum, D_80135DFA_lastPunchPower >> 1);
    num_split(D_80168AD8_hitsNum, D_80135DEC_trainingHits);
    num_split(D_801687C0_bestPowerNum, D_80135D5C_bestPunchPower >> 1);
    num_split(D_80168E88_bestHitsNum, D_80135D54_bestTrainingHits);
}
