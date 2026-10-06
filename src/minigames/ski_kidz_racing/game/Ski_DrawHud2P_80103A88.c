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
    s16 x0;                             // SPRT x0
    s16 y0;                             // SPRT y0
    u16 uv;                             // SPRT u0 | v0 << 8, one halfword
    u16 clut;                           // SPRT clut
    s32 wh;                             // SPRT w | h << 16, one word
} Box;

extern u8 *D_801403A4_curOt;
extern s16 D_80140366_textClut;
extern s16 D_801403D8_textGlyphCount;
extern s16 D_801403D0_bufIdx;
extern u16 D_80140278_rankSpriteUV2P[4];
extern u16 D_80140280_rankSpriteClut2P[4];
extern s16 D_8014034C_speedKmh[4];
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
extern Box D_801558D0_rankSprites[];
extern s16 D_80179D58_gridOrder[];
extern s16 D_80179D38_rankOrder[];
extern SkiRacer D_80141E30_racers[];
extern u8 D_80140270_strLapCountFmt[];
extern u8 D_80140268_strSpeedFmt[];
extern s16 D_8014050C_courseLaps __attribute__((section(".data")));

extern void Ski_DrawPropText_8010147C(s16, s16, u8 *, s16);
extern void func_80127F58(void *, void *);
extern void func_80128098(SubA *);
extern void func_80127FD8(SubA *, s32);
extern void func_80128008(SubA *, s32);
extern void func_80128148(SubB *, s32, s32, s32, s32);
extern void func_80124588(u8 *, u8 *, ...);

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
                func_80127F58(t, g);
            }
            x += 8;
        }
    }
}

void Ski_DrawHud2P_80103A88(s16 active) {
    u8 buf[0x40];
    u8 *ot;
    s16 i;
    s16 j;
    u8 *p;
    u8 *q;
    s16 y2;
    Entry *e;
    u16 t0;
    u16 t2;
    u16 t4;
    u16 t6;
    u16 t8;
    u16 tA;
    u16 tE;
    s16 y;
    s16 f;
    SkiRacer *pl;
    Box *b;

    ot = D_801403A4_curOt + 0x10F8;
    if (active != 0) {
        for (i = 1; i >= 0; i--) {
            if (D_8015DA08_messageTimers[i] == 0) {
                continue;
            }
            D_8015DA08_messageTimers[i]--;
            if ((D_8015DA08_messageTimers[i] & 0x3FFF) == 0) {
                D_8015DA08_messageTimers[i] = 0;
            }
            if ((D_8015DA08_messageTimers[i] ^ 0x10) & 0x8010) {
                p = D_80155920_messageText[i];
                if (p[0] == 0x18) {
                    Ski_DrawPropText_8010147C(D_80144E60_messageX[i], i ? 0xB0 : 0x30, p + 1, 0);
                } else if (p[0] == 0x1F && i == 0) {
                    func_80127F58(ot, &D_801420B0_textDrawModesCopy[D_801403D0_bufIdx]);
                    func_80127F58(ot, &D_80141D30_bannerSprites[D_801403D0_bufIdx]);
                    func_80127F58(ot, &D_80140518_bannerDrawMode[D_801403D0_bufIdx]);
                }
            }
            if (D_8015DA08_messageTimers[i] != 0) {
                if (D_8015DA08_messageTimers[i + 2] == 0) {
                    continue;
                }
                if ((D_8015DA08_messageTimers[i] & 0x3FFF) >= 0x41) {
                    continue;
                }
            }
            for (j = i; j < 6; j += 2) {
                D_8015DA08_messageTimers[j] = D_8015DA08_messageTimers[j + 2];
                D_80144E60_messageX[j] = D_80144E60_messageX[j + 2];
                D_80144E70_messageY[j] = D_80144E70_messageY[j + 2];
                D_80155920_messageText[j] = D_80155920_messageText[j + 2];
            }
            D_8015DA08_messageTimers[j] = 0;

            q = D_80155920_messageText[i];
            if (q[0] != 0x1F) {
                continue;
            }

            e = &D_8013832C_bannerTable[q[1]];
            D_80144E60_messageX[i] = e->x;
            D_80144E70_messageY[i] = e->y;

            t0 = e->x;
            t2 = e->y;
            t4 = e->w;
            t6 = e->h;
            t8 = e->u;
            tA = e->v;
            tE = e->clut;

            func_80128098(&D_80141D30_bannerSprites[0]);
            func_80127FD8(&D_80141D30_bannerSprites[0], 0);
            func_80128008(&D_80141D30_bannerSprites[0], 1);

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

            func_80128148(&D_80140518_bannerDrawMode[0], 0, 0, e->tpage, 0);

            D_80141D30_bannerSprites[1] = D_80141D30_bannerSprites[0];
            D_80140518_bannerDrawMode[1] = D_80140518_bannerDrawMode[0];
        }
    }
    for (j = 0; j < 2; j++) {
        y = (j != 0) << 7;
        y2 = y;
        pl = &D_80141E30_racers[D_80179D58_gridOrder[j]];
        f = D_80179D38_rankOrder[j] != D_80179D58_gridOrder[0];
        b = &D_801558D0_rankSprites[D_801403D0_bufIdx + j * 2];
        if (pl->flags & 0x6000) {
            b->x0 = 0x80;
            b->y0 = y + 0x30;
            b->uv = D_80140278_rankSpriteUV2P[f];
            b->wh = 0x200040;
            b->clut = D_80140280_rankSpriteClut2P[f];
            func_80127F58(ot, b);
        } else {
            b->x0 = 0x34;
            b->y0 = y + 0x48;
            b->uv = D_80140278_rankSpriteUV2P[f + 2];
            b->wh = 0x140020;
            b->clut = D_80140280_rankSpriteClut2P[f];
            func_80127F58(ot, b);
            func_80124588(buf, D_80140270_strLapCountFmt, pl->lap + 1, D_8014050C_courseLaps);
            text(0x38, y + 0x5E, buf, D_80140366_textClut);
        }
        func_80124588(buf, D_80140268_strSpeedFmt, D_8014034C_speedKmh[j]);
        text(0x30, y2 + 0x68, buf, D_80140366_textClut);
    }
    func_80127F58(ot, &D_8015F228_textDrawModes[D_801403D0_bufIdx]);
    func_80127F58(ot, &D_80141D58_courseMapSprites[D_801403D0_bufIdx]);
    func_80127F58(ot, &D_80144E28_courseMapDrawModes[D_801403D0_bufIdx]);
}
