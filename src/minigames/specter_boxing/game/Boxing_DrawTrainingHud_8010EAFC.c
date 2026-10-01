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

extern s16 D_800BCE94_bufIdx;
extern s16 D_800BCEEC_gaugeNeedle;
extern s16 D_800BCE58_bestPunchPower;
extern s16 D_800BCEF0_newRecordBlink;
extern u8 *D_800BCE4C_hudOt;
extern u16 D_80135F98_digitTexUv[];
extern u8 D_80135C44_powerDigitWidths[];
extern u8 D_80135C48_hitsDigitWidths[];
extern E36 D_80168C20_gaugeNeedlePoly[];
extern E36 D_80168C68_bestPowerNeedlePoly[];
extern E20 D_80168AB0_newRecordSprites[];
extern E20 D_80168948[];
extern E20 D_80168920[];
extern E20 D_80168E38[];
extern E20 D_80168E60[];
extern E20 D_80168E10[];
extern E12 D_80168908[];
extern E12 D_80168DF8[];
extern u8 D_801687C0_bestPowerNum[];
extern u8 D_80168E88_bestHitsNum[];
extern u8 D_80168CB0_lastPowerNum[];
extern u8 D_80168AD8_hitsNum[];
extern void Boxing_SetGaugeNeedle_8010E9E8(void *, s16);
extern void func_8011C3C8(u8 *, void *);

static inline void draw_num(u8 *base, s16 x, s16 y, u8 *widths) {
    s16 i;
    u8 *p;
    u16 tp;

    tp = D_80135F98_digitTexUv[0];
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

void Boxing_DrawTrainingHud_8010EAFC(void) {
    E36 *e;

    e = &D_80168C20_gaugeNeedlePoly[D_800BCE94_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8(e, D_800BCEEC_gaugeNeedle);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, e);
    e = &D_80168C68_bestPowerNeedlePoly[D_800BCE94_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8(e, D_800BCE58_bestPunchPower);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, e);
    if (D_800BCEF0_newRecordBlink & 8) {
        func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168AB0_newRecordSprites[D_800BCE94_bufIdx]);
    }
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168948[D_800BCE94_bufIdx]);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168920[D_800BCE94_bufIdx]);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168E38[D_800BCE94_bufIdx]);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168E60[D_800BCE94_bufIdx]);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168E10[D_800BCE94_bufIdx]);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168908[D_800BCE94_bufIdx]);
    draw_num(D_801687C0_bestPowerNum, 0xEC, 0xC8, D_80135C44_powerDigitWidths);
    draw_num(D_80168E88_bestHitsNum, 0xEC, 0xE4, D_80135C48_hitsDigitWidths);
    draw_num(D_80168CB0_lastPowerNum, 0x14, 0xC8, D_80135C44_powerDigitWidths);
    draw_num(D_80168AD8_hitsNum, 0x14, 0xE4, D_80135C48_hitsDigitWidths);
    func_8011C3C8(D_800BCE4C_hudOt + 0x34, &D_80168DF8[D_800BCE94_bufIdx]);
}
