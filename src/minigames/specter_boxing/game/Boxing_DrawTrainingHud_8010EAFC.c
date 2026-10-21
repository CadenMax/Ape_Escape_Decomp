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

extern s16 D_80135D98_bufIdx;
extern s16 D_80135DF0_gaugeNeedle;
extern s16 D_80135D5C_bestPunchPower;
extern s16 D_80135DF4_newRecordBlink;
extern u8 *D_80135D50_hudOt;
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
extern u8 D_801687C0_bestPowerNum[];
extern u8 D_80168E88_bestHitsNum[];
extern u8 D_80168CB0_lastPowerNum[];
extern u8 D_80168AD8_hitsNum[];
extern void Boxing_SetGaugeNeedle_8010E9E8(void *, s16);
extern void AddPrim(u8 *, void *);

static inline void draw_num(u8 *base, s16 x, s16 y, u8 *widths) {
    s16 i;
    u8 *p;
    u16 tp;

    tp = D_80135F98_digitTexUv[0];
    p = base + (D_80135D98_bufIdx * 0xA0 + 8);

    for (i = 0; i < 4; i++) {
        *(s16 *)(p + 8) = x;
        *(s16 *)(p + 0xA) = y;
        *(u16 *)(p + 0xC) = tp + *(base + i + 2) * 12;
        AddPrim(D_80135D50_hudOt + 0x34, p);
        p += 0x14;
        x += widths[i];
    }
}

void Boxing_DrawTrainingHud_8010EAFC(void) {
    E36 *e;

    e = &D_80168C20_gaugeNeedlePoly[D_80135D98_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8(e, D_80135DF0_gaugeNeedle);
    AddPrim(D_80135D50_hudOt + 0x34, e);
    e = &D_80168C68_bestPowerNeedlePoly[D_80135D98_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8(e, D_80135D5C_bestPunchPower);
    AddPrim(D_80135D50_hudOt + 0x34, e);

    if (D_80135DF4_newRecordBlink & 8) {
        AddPrim(D_80135D50_hudOt + 0x34, &D_80168AB0_newRecordSprites[D_80135D98_bufIdx]);
    }

    AddPrim(D_80135D50_hudOt + 0x34, &D_80168948_bestPowerPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0x34, &D_80168920_bestHitsPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0x34, &D_80168E38_gaugeDialSprites[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0x34, &D_80168E60_lastPowerPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0x34, &D_80168E10_hitsPanel[D_80135D98_bufIdx]);
    AddPrim(D_80135D50_hudOt + 0x34, &D_80168908_tex16DrawModes[D_80135D98_bufIdx]);
    draw_num(D_801687C0_bestPowerNum, 0xEC, 0xC8, D_80135C44_powerDigitWidths);
    draw_num(D_80168E88_bestHitsNum, 0xEC, 0xE4, D_80135C48_hitsDigitWidths);
    draw_num(D_80168CB0_lastPowerNum, 0x14, 0xC8, D_80135C44_powerDigitWidths);
    draw_num(D_80168AD8_hitsNum, 0x14, 0xE4, D_80135C48_hitsDigitWidths);
    AddPrim(D_80135D50_hudOt + 0x34, &D_80168DF8_tex15DrawModes[D_80135D98_bufIdx]);
}
