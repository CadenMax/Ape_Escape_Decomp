#include "ctx.h"

typedef struct {
    u32 tag;
    u32 rgbc;
    s16 x0;
    s16 y0;
    u16 uv;                             // u0 | v0 << 8
    u16 clut;
    s16 w;
    s16 h;
} NumSprt;

typedef struct {
    s16 val;
    u8 d[4];
    u8 pad6[2];
    NumSprt spr[2][8];                  // per frame buffer, one per digit slot
} Num;

extern s16 D_80135DEE_gaugeTarget;
extern s16 D_80135DF2_gaugeHoldTimer;
extern s16 D_80135DEC_trainingHits;
extern s16 D_80135D54_bestTrainingHits;
extern s16 D_80135DD2_newRecordDelay;
extern s16 D_80135D98_bufIdx;
extern u32 *D_80135D50_hudOt;
extern u16 D_80135F98_digitTexUv[];
extern void AddPrim(u32 *, void *);

void Boxing_CountTrainingHit_80110650(s16 arg0) {
    if (arg0 > D_80135DEE_gaugeTarget) {
        D_80135DEE_gaugeTarget = arg0;
        D_80135DF2_gaugeHoldTimer = 0x10;
    }

    D_80135DEC_trainingHits++;
    if (D_80135D54_bestTrainingHits < D_80135DEC_trainingHits) {
        D_80135D54_bestTrainingHits = D_80135DEC_trainingHits;
        D_80135DD2_newRecordDelay = 1;
    }
}

void func_801106A4(Num *n, s16 x, s16 y, u8 *widths) {
    s16 i;
    NumSprt *p;
    u16 *uv;
    u16 tp;

    tp = D_80135F98_digitTexUv[0];
    p = n->spr[D_80135D98_bufIdx];

    for (i = 0; i < 4; i++) {
        p->x0 = x;
        p->y0 = y;
        uv = &p->uv;    // stored through a plain u16 pointer: the member store schedules differently
        *uv = tp + n->d[i] * 12;
        AddPrim(D_80135D50_hudOt + 0xD, p);
        p++;
        x += widths[i];
    }
}
