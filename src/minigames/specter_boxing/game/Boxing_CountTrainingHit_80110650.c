#include "ctx.h"
#include "mini2_sprt.h"

typedef struct {
    s16 val;
    u8 d[4];
    u8 pad6[2];
    SPRT spr[2][8];                  // per frame buffer, one per digit slot
} Num;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135DEC_trainingHits = 0;
s16 D_80135DEE_gaugeTarget = 0;
s16 D_80135DF2_gaugeHoldTimer = 0;

void Boxing_CountTrainingHit_80110650(s16 gauge) {
    if (gauge > D_80135DEE_gaugeTarget) {
        D_80135DEE_gaugeTarget = gauge;
        D_80135DF2_gaugeHoldTimer = 0x10;
    }

    D_80135DEC_trainingHits++;
    if (D_80135D54_bestTrainingHits < D_80135DEC_trainingHits) {
        D_80135D54_bestTrainingHits = D_80135DEC_trainingHits;
        D_80135DD2_newRecordDelay = 1;
    }
}

void Boxing_DrawNumber_801106A4(Num *n, s16 x, s16 y, u8 *widths) {
    s16 i;
    SPRT *p;
    u16 *uv;
    u16 tp;

    tp = D_80135F98_digitTexUv[0];
    p = n->spr[D_80135D98_bufIdx];

    for (i = 0; i < 4; i++) {
        p->x0 = x;
        p->y0 = y;
        uv = &*(u16 *)&p->u0;    // stored through a plain u16 pointer: the member store schedules differently
        *uv = tp + n->d[i] * 12;
        AddPrim(D_80135D50_hudOt + 0xD, p);
        p++;
        x += widths[i];
    }
}
