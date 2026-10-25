#include "ctx.h"

typedef struct {
    u8 b[36];
} E36;

typedef struct {
    u8 b[20];
} E20;

typedef struct {
    u8 b[12];
} E12;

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

extern s16 D_80135D98_bufIdx;
extern s16 D_80135DF0_gaugeNeedle;
extern s16 D_80135D5C_bestPunchPower;
extern s16 D_80135DF4_newRecordBlink;
extern u32 *D_80135D50_hudOt;
extern u16 D_80135F98_digitTexUv[];
extern u8 D_80135C44_powerDigitWidths[];
extern u8 D_80135C48_hitsDigitWidths[];
extern E36 D_80168C20_gaugeNeedlePoly[];
extern E36 D_80168C68_bestPowerNeedlePoly[];
extern E20 D_80168AB0_newRecordSprites[];
extern E20 D_80168948_bestPowerPanel[];
extern E20 D_80168920_bestHitsPanel[];
extern E20 D_80168E38_gaugeDialSprites[];
extern E20 D_80168E60_lastPowerPanel[];
extern E20 D_80168E10_hitsPanel[];
extern E12 D_80168908_tex16DrawModes[];
extern E12 D_80168DF8_tex15DrawModes[];
extern Num D_801687C0_bestPowerNum[];
extern Num D_80168E88_bestHitsNum[];
extern Num D_80168CB0_lastPowerNum[];
extern Num D_80168AD8_hitsNum[];
extern void Boxing_SetGaugeNeedle_8010E9E8(void *, s16);
extern void AddPrim(u32 *, void *);

static inline void draw_num(Num *n, s16 x, s16 y, u8 *widths) {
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

void Boxing_DrawTrainingHud_8010EAFC(void) {
    E36 *e;

    e = &D_80168C20_gaugeNeedlePoly[D_80135D98_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8(e, D_80135DF0_gaugeNeedle);
    AddPrim(D_80135D50_hudOt + 0xD, e);
    e = &D_80168C68_bestPowerNeedlePoly[D_80135D98_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8(e, D_80135D5C_bestPunchPower);
    AddPrim(D_80135D50_hudOt + 0xD, e);

    if (D_80135DF4_newRecordBlink & 8) {
        AddPrim(D_80135D50_hudOt + 0xD, &D_80168AB0_newRecordSprites[D_80135D98_bufIdx]);
    }

    AddPrim(D_80135D50_hudOt + 0xD, &D_80168948_bestPowerPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0xD, &D_80168920_bestHitsPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0xD, &D_80168E38_gaugeDialSprites[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0xD, &D_80168E60_lastPowerPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0xD, &D_80168E10_hitsPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0xD, &D_80168908_tex16DrawModes[D_80135D98_bufIdx]);
    draw_num(D_801687C0_bestPowerNum, 0xEC, 0xC8, D_80135C44_powerDigitWidths);
    draw_num(D_80168E88_bestHitsNum, 0xEC, 0xE4, D_80135C48_hitsDigitWidths);
    draw_num(D_80168CB0_lastPowerNum, 0x14, 0xC8, D_80135C44_powerDigitWidths);
    draw_num(D_80168AD8_hitsNum, 0x14, 0xE4, D_80135C48_hitsDigitWidths);
    AddPrim(D_80135D50_hudOt + 0xD, &D_80168DF8_tex15DrawModes[D_80135D98_bufIdx]);
}
