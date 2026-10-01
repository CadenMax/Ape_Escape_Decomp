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
extern Num D_801687C0_bestPowerNum[];
extern Num D_80168E88_bestHitsNum[];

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

void Boxing_UpdateTrainingMeter_8010E4B4(void) {
    s16 d;
    s16 s;
    s16 t;

    if (D_800BCEEE_gaugeHoldTimer != 0) {
        D_800BCEEE_gaugeHoldTimer--;
    } else {
        t = D_800BCEEA_gaugeTarget - 4;
        D_800BCEEA_gaugeTarget = t - (D_800BCEEA_gaugeTarget >> 3);
        if (D_800BCEEA_gaugeTarget < 0) {
            D_800BCEEA_gaugeTarget = 0;
        }
    }
    d = D_800BCEEA_gaugeTarget - D_800BCEEC_gaugeNeedle;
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
    t = D_800BCEF2_gaugeNeedleVel + s;
    D_800BCEF2_gaugeNeedleVel = t - (t >> 3);
    if ((u16)(D_800BCEEA_gaugeTarget - D_800BCEEC_gaugeNeedle + 0x20) < 0x42 && (u16)(D_800BCEF2_gaugeNeedleVel + 0x20) < 0x42) {
        D_800BCEF2_gaugeNeedleVel = 0;
        D_800BCEEC_gaugeNeedle = D_800BCEEA_gaugeTarget;
    } else {
        D_800BCEEC_gaugeNeedle += D_800BCEF2_gaugeNeedleVel;
    }
    if (D_800BCEEC_gaugeNeedle > D_800BCEF4_sessionMaxPower) {
        D_800BCEF4_sessionMaxPower = D_800BCEEC_gaugeNeedle;
    }
    if (D_800BCEEC_gaugeNeedle > D_800BCEF6_lastPunchPower && D_800BCEEE_gaugeHoldTimer != 0) {
        D_800BCEF6_lastPunchPower = D_800BCEEC_gaugeNeedle;
        D_800BCEF8_lastPowerHoldTimer = 0x5A;
    }
    if (D_800BCEF8_lastPowerHoldTimer != 0) {
        D_800BCEF8_lastPowerHoldTimer--;
    } else {
        D_800BCEF6_lastPunchPower = D_800BCEEC_gaugeNeedle;
    }
    if (D_800BCEF4_sessionMaxPower > D_800BCE58_bestPunchPower) {
        D_800BCE58_bestPunchPower = D_800BCEF4_sessionMaxPower;
        D_800BCECE_newRecordDelay = 2;
    }
    if (D_800BCECE_newRecordDelay != 0) {
        if (--D_800BCECE_newRecordDelay == 0) {
            D_800BCEF0_newRecordBlink = 0x80;
        }
    }
    if (D_800BCEF0_newRecordBlink != 0) {
        D_800BCEF0_newRecordBlink--;
    }
    num_split(D_80168CB0_lastPowerNum, D_800BCEF6_lastPunchPower >> 1);
    num_split(D_80168AD8_hitsNum, D_800BCEE8_trainingHits);
    num_split(D_801687C0_bestPowerNum, D_800BCE58_bestPunchPower >> 1);
    num_split(D_80168E88_bestHitsNum, D_800BCE50_bestTrainingHits);
}
