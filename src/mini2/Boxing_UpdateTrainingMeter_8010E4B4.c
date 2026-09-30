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
extern Num D_801687C0[];
extern Num D_80168E88[];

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

void Boxing_UpdateTrainingMeter_8010E4B4(void) {
    s16 d;
    s16 s;
    s16 t;

    if (D_800BCEEE != 0) {
        D_800BCEEE--;
    } else {
        t = D_800BCEEA - 4;
        D_800BCEEA = t - (D_800BCEEA >> 3);
        if (D_800BCEEA < 0) {
            D_800BCEEA = 0;
        }
    }
    d = D_800BCEEA - D_800BCEEC_gaugeNeedle;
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
    t = D_800BCEF2 + s;
    D_800BCEF2 = t - (t >> 3);
    if ((u16)(D_800BCEEA - D_800BCEEC_gaugeNeedle + 0x20) < 0x42 && (u16)(D_800BCEF2 + 0x20) < 0x42) {
        D_800BCEF2 = 0;
        D_800BCEEC_gaugeNeedle = D_800BCEEA;
    } else {
        D_800BCEEC_gaugeNeedle += D_800BCEF2;
    }
    if (D_800BCEEC_gaugeNeedle > D_800BCEF4_sessionMaxPower) {
        D_800BCEF4_sessionMaxPower = D_800BCEEC_gaugeNeedle;
    }
    if (D_800BCEEC_gaugeNeedle > D_800BCEF6_lastPunchPower && D_800BCEEE != 0) {
        D_800BCEF6_lastPunchPower = D_800BCEEC_gaugeNeedle;
        D_800BCEF8 = 0x5A;
    }
    if (D_800BCEF8 != 0) {
        D_800BCEF8--;
    } else {
        D_800BCEF6_lastPunchPower = D_800BCEEC_gaugeNeedle;
    }
    if (D_800BCEF4_sessionMaxPower > D_800BCE58_bestPunchPower) {
        D_800BCE58_bestPunchPower = D_800BCEF4_sessionMaxPower;
        D_800BCECE = 2;
    }
    if (D_800BCECE != 0) {
        if (--D_800BCECE == 0) {
            D_800BCEF0 = 0x80;
        }
    }
    if (D_800BCEF0 != 0) {
        D_800BCEF0--;
    }
    num_split(D_80168CB0, D_800BCEF6_lastPunchPower >> 1);
    num_split(D_80168AD8, D_800BCEE8_trainingHits);
    num_split(D_801687C0, D_800BCE58_bestPunchPower >> 1);
    num_split(D_80168E88, D_800BCE50_bestTrainingHits);
}
