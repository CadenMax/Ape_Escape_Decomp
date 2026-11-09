#include "ctx.h"
#include "mini2_sprt.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_80135C44_powerDigitWidths[];
extern u8 D_80135C48_hitsDigitWidths[];

// Data other files use too (declared in their headers), defined in the file that owns it.
u16 D_80135F98_digitTexUv[] = { 0 };

static inline void draw_num(BoxingNumber *n, s16 x, s16 y, u8 *widths) {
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

void Boxing_DrawTrainingHud_8010EAFC(s32 unused) {
    POLY_G4 *e;

    e = &D_80168C20_gaugeNeedlePoly[D_80135D98_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8((POLY_FT4 *)e, D_80135DF0_gaugeNeedle);
    AddPrim(D_80135D50_hudOt + 0xD, e);
    e = &D_80168C68_bestPowerNeedlePoly[D_80135D98_bufIdx];
    Boxing_SetGaugeNeedle_8010E9E8((POLY_FT4 *)e, D_80135D5C_bestPunchPower);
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
