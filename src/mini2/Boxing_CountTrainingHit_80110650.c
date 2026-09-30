#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s16 x0;
    s16 y0;
    u16 uv;
    u8 padE[6];
} Pk;

extern s16 D_800BCEEA;
extern s16 D_800BCEEE;
extern s16 D_800BCEE8_trainingHits;
extern s16 D_800BCE50_bestTrainingHits;
extern s16 D_800BCECE;
extern s16 D_800BCE94_bufIdx;
extern u8 *D_800BCE4C_hudOt;
extern u16 D_80135F98[];
extern void func_8011C3C8(u8 *, u8 *);

void Boxing_CountTrainingHit_80110650(s16 arg0) {
    if (arg0 > D_800BCEEA) {
        D_800BCEEA = arg0;
        D_800BCEEE = 0x10;
    }
    D_800BCEE8_trainingHits++;
    if (D_800BCE50_bestTrainingHits < D_800BCEE8_trainingHits) {
        D_800BCE50_bestTrainingHits = D_800BCEE8_trainingHits;
        D_800BCECE = 1;
    }
}

void func_801106A4(u8 *base, s16 x, s16 y, u8 *widths) {
    s16 i;
    u8 *p;
    u16 tp;

    tp = D_80135F98[0];
    p = base + (D_800BCE94_bufIdx * 0xA0 + 8);
    for (i = 0; i < 4; i++) {
        *(s16 *)(p + 8) = x;
        *(s16 *)(p + 0xA) = y;
        *(u16 *)(p + 0xC) = tp + *(base + i + 2) * 12;
        func_8011C3C8(D_800BCE4C_hudOt + 0x34, p);
        p += 0x14;
        x += widths[i];
    }
}
