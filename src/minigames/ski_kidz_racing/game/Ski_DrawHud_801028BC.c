#include "ctx.h"
#include "skiracer.h"

typedef struct {
    s32 unk0; // 0x00
    u8 r0;                              // SPRT r0
    u8 g0;                              // SPRT g0
    u8 b0;                              // SPRT b0
    u8 unk7; // 0x07
    s16 x0;                             // SPRT x0
    s16 y0;                             // SPRT y0
    u8 u0;                              // SPRT u0
    u8 v0;                              // SPRT v0
    s16 clut;                           // SPRT clut
    s16 w;                              // SPRT w
    s16 h;                              // SPRT h
} SubA;

typedef struct {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
} SubB;

typedef struct {
    u16 x;                              // screen x
    u16 y;                              // screen y
    u16 w;                              // width
    u16 h;                              // height
    u16 u;                              // texture u
    u16 v;                              // texture v
    s16 tpage;                          // texture page, for SetDrawMode
    u16 clut;                           // CLUT
} Entry;

typedef struct {
    u8 pad0[8];
    s16 x0;                             // SPRT_8 x0, pen x
    s16 y0;                             // SPRT_8 y0, pen y
    u8 u0;                              // SPRT_8 u0, (c & 0xF) << 3
    u8 v0;                              // SPRT_8 v0, (c & 0x70) >> 1
    s16 clut;                           // SPRT_8 clut
} Glyph;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 clut;                           // SPRT clut
    s32 unk10;
} Box;

extern u8 *D_801403A4_curOt;
extern s16 D_80140366_textClut;
extern s16 D_801403D8_textGlyphCount;
extern s16 D_801403D0_bufIdx;
extern u16 D_801403F8_raceFlags;
extern s16 D_8014043A_course;
extern s16 D_80140380_player1Char;
extern s16 D_801403B8_lapCount;
extern s16 D_80140428_lapFlash[4];
extern s16 D_80140346_curLap;
extern s16 D_8014034C_speedKmh;
extern Glyph D_80140D30_textGlyphs[][0x80];
extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern Entry D_8013832C_bannerTable[];
extern SubA D_80141D30_bannerSprites[];
extern SubB D_80140518_bannerDrawMode[];
extern SubB D_801420B0_textDrawModesCopy[];
extern SubB D_8015F228_textDrawModes[];
extern SubA D_80141D58_courseMapSprites[];
extern SubB D_80144E28_courseMapDrawModes[];
extern SubA D_80142AC8_fastestLapLabelSprites[];
extern SubA D_80145898_totalTimeLabelSprites[];
extern SubA D_80142AF0_lapTimeLabelSprites[];
extern Box D_801558D0_rankSprites[];
extern u16 D_801558DC_rankSpritesUv[];
extern SubA D_8015D940_rankIconSprites[];
#define SPR2(i, b) (&((SubA (*)[2])D_8015D940_rankIconSprites)[i][b])
extern s16 D_80179D38_rankOrder[];
extern s16 D_80179C48_timeFlash[];
extern SkiRacer D_80141E30_racers[];
extern u8 D_80141E86_racerRaceTimes[][0x80];
extern u8 D_80179D68_fastestLapTimes[][4];
extern u8 D_80142B18_lapTimes[][4];
extern u8 D_80179BB8_racerTimes[][4];
extern u8 D_801383B0_rankLabels[][4];
extern u16 D_8013838C_rankSpriteUV[];
extern u16 D_80138398_rankSpriteClut[];
extern u16 D_801383A4_charIconXOffset[];
extern u8 D_80140270_strLapCountFmt[];
extern u8 D_80140268_strSpeedFmt[];
extern u8 D_80140260_strLapTimeRowFmt[];
extern s16 D_80140490_camRacer __attribute__((section(".data")));
extern s16 D_8014050C_courseLaps __attribute__((section(".data")));

extern void Ski_DrawPropText_8010147C(s32, s32, u8 *, s32);
extern void AddPrim(void *, void *);
extern void SetSprt(SubA *);
extern void SetSemiTrans(SubA *, s32);
extern void SetShadeTex(SubA *, s32);
extern void SetDrawMode(SubB *, s32, s32, s32, s32);
extern void sprintf(u8 *, u8 *, ...);
extern u8 *Ski_FormatTime_8010198C(void *);

static inline void text(s16 x, s16 y, u8 *str, s16 clut) {
    u8 c;
    s16 x0;
    u8 *t;
    Glyph *g;

    x0 = x;
    t = D_801403A4_curOt + 0x10F8;
    for (;;) {
        c = *str++;
        if (c == 0) {
            return;
        }
        if (c < 0x20) {
            if (c == 0xA) {
                x = x0;
                y += 8;
            }
            if (c >= 0x10) {
                clut = D_80140366_textClut + c - 0x10;
            }
        } else {
            if (c != 0x20) {
                c -= 0x20;
                if (D_801403D8_textGlyphCount >= 0x80) {
                    return;
                }
                g = &D_80140D30_textGlyphs[D_801403D0_bufIdx][D_801403D8_textGlyphCount++];
                g->u0 = (c & 0xF) << 3;
                g->clut = clut;
                g->x0 = x;
                g->y0 = y;
                g->v0 = (c & 0x70) >> 1;
                AddPrim(t, g);
            }
            x += 8;
        }
    }
}

void Ski_DrawHud_801028BC(s16 active) {
    u8 buf[0x40];
    u8 *ot;
    s16 j;
    s16 k;
    u8 *p;
    u8 *q;
    Entry *e;
    u16 t0;
    u16 t2;
    u16 t4;
    u16 t6;
    u16 t8;
    u16 tA;
    u16 tE;
    s16 id;
    u8 (*pn)[0x80];
    u16 *pd;
    s16 v;
    s16 x;
    s16 y;
    s16 col;
    SkiRacer *pl;
    SubA *sp;

    ot = D_801403A4_curOt + 0x10F8;
    if (active != 0) {
        if (D_8015DA08_messageTimers[0] != 0) {
            D_8015DA08_messageTimers[0]--;
            if ((D_8015DA08_messageTimers[0] & 0x3FFF) == 0) {
                D_8015DA08_messageTimers[0] = 0;
            }
            if ((D_8015DA08_messageTimers[0] ^ 0x10) & 0x8010) {
                p = D_80155920_messageText[0];
                if (p[0] == 0x18) {
                    Ski_DrawPropText_8010147C(D_80144E60_messageX[0], D_80144E70_messageY[0], p + 1, 0);
                } else if (p[0] == 0x1F) {
                    AddPrim(ot, &D_801420B0_textDrawModesCopy[D_801403D0_bufIdx]);
                    AddPrim(ot, &D_80141D30_bannerSprites[D_801403D0_bufIdx]);
                    AddPrim(ot, &D_80140518_bannerDrawMode[D_801403D0_bufIdx]);
                } else {
                    text(D_80144E60_messageX[0], D_80144E70_messageY[0], p, D_80140366_textClut);
                }
            }
            if (D_8015DA08_messageTimers[0] == 0 || (D_8015DA08_messageTimers[2] != 0 && (D_8015DA08_messageTimers[0] & 0x3FFF) < 0x41)) {
                for (k = 0; k < 6; k++) {
                    D_8015DA08_messageTimers[k] = D_8015DA08_messageTimers[k + 2];
                    D_80144E60_messageX[k] = D_80144E60_messageX[k + 2];
                    D_80144E70_messageY[k] = D_80144E70_messageY[k + 2];
                    D_80155920_messageText[k] = D_80155920_messageText[k + 2];
                }
                D_8015DA08_messageTimers[k] = 0;

                q = D_80155920_messageText[0];
                if (q[0] == 0x1F) {
                    e = &D_8013832C_bannerTable[q[1]];
                    D_80144E60_messageX[0] = e->x;
                    D_80144E70_messageY[0] = e->y;

                    t0 = e->x;
                    t2 = e->y;
                    t4 = e->w;
                    t6 = e->h;
                    t8 = e->u;
                    tA = e->v;
                    tE = e->clut;

                    SetSprt(&D_80141D30_bannerSprites[0]);
                    SetSemiTrans(&D_80141D30_bannerSprites[0], 0);
                    SetShadeTex(&D_80141D30_bannerSprites[0], 1);

                    D_80141D30_bannerSprites[0].r0 = 0x80;
                    D_80141D30_bannerSprites[0].g0 = 0x80;
                    D_80141D30_bannerSprites[0].b0 = 0x80;
                    D_80141D30_bannerSprites[0].x0 = t0;
                    D_80141D30_bannerSprites[0].y0 = t2;
                    D_80141D30_bannerSprites[0].w = t4;
                    D_80141D30_bannerSprites[0].h = t6;
                    D_80141D30_bannerSprites[0].u0 = t8;
                    D_80141D30_bannerSprites[0].v0 = tA;
                    D_80141D30_bannerSprites[0].clut = tE;

                    SetDrawMode(&D_80140518_bannerDrawMode[0], 0, 0, e->tpage, 0);

                    D_80141D30_bannerSprites[1] = D_80141D30_bannerSprites[0];
                    D_80140518_bannerDrawMode[1] = D_80140518_bannerDrawMode[0];
                }
            }
        }
    } else if (D_8015DA08_messageTimers[0] & 0x4000) {
        p = D_80155920_messageText[0];
        if (p[0] == 0x18) {
            Ski_DrawPropText_8010147C(D_80144E60_messageX[0], D_80144E70_messageY[0], p + 1, 0);
        } else if (p[0] == 0x1F) {
            AddPrim(ot, &D_801420B0_textDrawModesCopy[D_801403D0_bufIdx]);
            AddPrim(ot, &D_80141D30_bannerSprites[D_801403D0_bufIdx]);
            AddPrim(ot, &D_80140518_bannerDrawMode[D_801403D0_bufIdx]);
        } else {
            text(D_80144E60_messageX[0], D_80144E70_messageY[0], p, D_80140366_textClut);
        }
    }
    AddPrim(ot, &D_80142AC8_fastestLapLabelSprites[D_801403D0_bufIdx]);
    text(0x10, 0x48, Ski_FormatTime_8010198C(D_80179D68_fastestLapTimes[D_8014043A_course]), D_80140366_textClut);
    if (!(D_801403F8_raceFlags & 0x80)) {
        AddPrim(ot, &D_80145898_totalTimeLabelSprites[D_801403D0_bufIdx]);
        text(0x10, 0x60, Ski_FormatTime_8010198C(D_80141E86_racerRaceTimes[D_80140380_player1Char]), D_80140366_textClut);
    }
    AddPrim(ot, &D_80142AF0_lapTimeLabelSprites[D_801403D0_bufIdx]);
    for (k = 0; k < D_801403B8_lapCount; k++) {
        if (active != 0) {
            v = D_80140428_lapFlash[k];
            if (v != 0) {
                D_80140428_lapFlash[k] = v - 1;
            }
        } else {
            v = 0;
        }
        if (!(v & 0x10)) {
            sprintf(buf, D_80140260_strLapTimeRowFmt, k == D_80140346_curLap ? 0x14 : 0x10, Ski_FormatTime_8010198C(D_80142B18_lapTimes[k]));
            text(0x1C, k * 8 + 0x18, buf, D_80140366_textClut);
        }
    }
    sprintf(buf, D_80140268_strSpeedFmt, D_8014034C_speedKmh);
    text(0x10, 0xE0, buf, D_80140366_textClut);
    for (k = 0; k < 5; k++) {
        id = D_80179D38_rankOrder[k];
        pd = D_801558DC_rankSpritesUv;
        if (id == D_80140490_camRacer && (D_80141E30_racers[id].flags & 0x6000)) {
            Box *pv = D_801558D0_rankSprites;
            *(u16 *)((u8 *)pd + D_801403D0_bufIdx * 20) = D_8013838C_rankSpriteUV[k];
            D_801558D0_rankSprites[D_801403D0_bufIdx].clut = D_80138398_rankSpriteClut[k];
            AddPrim(ot, &D_801558D0_rankSprites[D_801403D0_bufIdx]);
        }
        if (active != 0) {
            s16 *b = D_80179C48_timeFlash;
            s16 *c = (s16 *)((id << 1) + (u32)b);
            if (*c != 0) {
                pn = D_80141E86_racerRaceTimes;
                (*c)--;
            }
            v = *c;
        } else {
            v = 0;
        }
        if (!(v & 0x10)) {
            x = k * 8 + 0x78;
            y = k * 12 + 4;
            col = D_80140366_textClut;
            sp = (SubA *)((u8 *)D_8015D940_rankIconSprites + (D_801403D0_bufIdx * 20 + id * 40));
            sp->x0 = x + D_801383A4_charIconXOffset[D_80141E30_racers[id].character];
            sp->y0 = y;
            if (id == D_80140380_player1Char) {
                col += 2;
                SetShadeTex(SPR2(id, D_801403D0_bufIdx), 1);
            } else {
                SetShadeTex(SPR2(id, D_801403D0_bufIdx), 0);
            }
            AddPrim(ot, SPR2(id, D_801403D0_bufIdx));
            x += 0x18;
            y += 8;
            if (D_801403F8_raceFlags & 0x80) {
                text(x, y, Ski_FormatTime_8010198C(D_80179BB8_racerTimes[id]), col);
            } else {
                if (D_80141E30_racers[id].flags & 0x6000) {
                    if (D_80141E30_racers[id].flags & 0x4000) {
                        text(x, y, Ski_FormatTime_8010198C((u8 *)((id << 7) + (u32)pn)), col);
                    } else {
                        text(x + 8, y, D_801383B0_rankLabels[k], col);
                    }
                } else {
                    sprintf(buf, D_80140270_strLapCountFmt, D_80141E30_racers[id].lap + 1, D_8014050C_courseLaps);
                    text(x + 8, y, buf, col);
                }
            }
        }
    }
    AddPrim(ot, &D_8015F228_textDrawModes[D_801403D0_bufIdx]);
    AddPrim(ot, &D_80141D58_courseMapSprites[D_801403D0_bufIdx]);
    AddPrim(ot, &D_80144E28_courseMapDrawModes[D_801403D0_bufIdx]);
}
