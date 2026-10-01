#include "ctx.h"
#include "skiracer.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} SubA;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} SubB;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
} Entry;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Glyph;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    s32 unk10;
} Box;

extern u8 *D_800BCE6C_curOt;
extern s16 D_800BCE2E_textClut;
extern s16 D_800BCEA0_textGlyphCount;
extern s16 D_800BCE98_bufIdx;
extern u16 D_800BCD40_rankSpriteUV2P[4];
extern u16 D_800BCD48_rankSpriteClut2P[4];
extern s16 D_800BCE14[4];
extern Glyph D_80140D30_textGlyphs[][0x80];
extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern Entry D_8013832C_bannerTable[];
extern SubA D_80141D30_bannerSprites[];
extern SubB D_80140518_bannerDrawMode[];
extern SubB D_801420B0[];
extern SubB D_8015F228_textDrawModes[];
extern SubA D_80141D58_courseMapSprites[];
extern SubB D_80144E28_courseMapDrawModes[];
extern Box D_801558D0_rankSprites[];
extern s16 D_80179D58_gridOrder[];
extern s16 D_80179D38_rankOrder[];
extern SkiRacer D_80141E30_racers[];
extern u8 D_80140270_strLapCountFmt[];
extern u8 D_80140268[];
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
    t = D_800BCE6C_curOt + 0x10F8;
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
                clut = D_800BCE2E_textClut + c - 0x10;
            }
        } else {
            if (c != 0x20) {
                c -= 0x20;
                if (D_800BCEA0_textGlyphCount >= 0x80) {
                    return;
                }
                g = &D_80140D30_textGlyphs[D_800BCE98_bufIdx][D_800BCEA0_textGlyphCount++];
                g->unkC = (c & 0xF) << 3;
                g->unkE = clut;
                g->unk8 = x;
                g->unkA = y;
                g->unkD = (c & 0x70) >> 1;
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

    ot = D_800BCE6C_curOt + 0x10F8;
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
                    func_80127F58(ot, &D_801420B0[D_800BCE98_bufIdx]);
                    func_80127F58(ot, &D_80141D30_bannerSprites[D_800BCE98_bufIdx]);
                    func_80127F58(ot, &D_80140518_bannerDrawMode[D_800BCE98_bufIdx]);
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
            D_80144E60_messageX[i] = e->unk0;
            D_80144E70_messageY[i] = e->unk2;

            t0 = e->unk0;
            t2 = e->unk2;
            t4 = e->unk4;
            t6 = e->unk6;
            t8 = e->unk8;
            tA = e->unkA;
            tE = e->unkE;

            func_80128098(&D_80141D30_bannerSprites[0]);
            func_80127FD8(&D_80141D30_bannerSprites[0], 0);
            func_80128008(&D_80141D30_bannerSprites[0], 1);

            D_80141D30_bannerSprites[0].unk4 = 0x80;
            D_80141D30_bannerSprites[0].unk5 = 0x80;
            D_80141D30_bannerSprites[0].unk6 = 0x80;
            D_80141D30_bannerSprites[0].unk8 = t0;
            D_80141D30_bannerSprites[0].unkA = t2;
            D_80141D30_bannerSprites[0].unk10 = t4;
            D_80141D30_bannerSprites[0].unk12 = t6;
            D_80141D30_bannerSprites[0].unkC = t8;
            D_80141D30_bannerSprites[0].unkD = tA;
            D_80141D30_bannerSprites[0].unkE = tE;

            func_80128148(&D_80140518_bannerDrawMode[0], 0, 0, e->unkC, 0);

            D_80141D30_bannerSprites[1] = D_80141D30_bannerSprites[0];
            D_80140518_bannerDrawMode[1] = D_80140518_bannerDrawMode[0];
        }
    }
    for (j = 0; j < 2; j++) {
        y = (j != 0) << 7;
        y2 = y;
        pl = &D_80141E30_racers[D_80179D58_gridOrder[j]];
        f = D_80179D38_rankOrder[j] != D_80179D58_gridOrder[0];
        b = &D_801558D0_rankSprites[D_800BCE98_bufIdx + j * 2];
        if (pl->flags & 0x6000) {
            b->unk8 = 0x80;
            b->unkA = y + 0x30;
            b->unkC = D_800BCD40_rankSpriteUV2P[f];
            b->unk10 = 0x200040;
            b->unkE = D_800BCD48_rankSpriteClut2P[f];
            func_80127F58(ot, b);
        } else {
            b->unk8 = 0x34;
            b->unkA = y + 0x48;
            b->unkC = D_800BCD40_rankSpriteUV2P[f + 2];
            b->unk10 = 0x140020;
            b->unkE = D_800BCD48_rankSpriteClut2P[f];
            func_80127F58(ot, b);
            func_80124588(buf, D_80140270_strLapCountFmt, pl->lap + 1, D_8014050C_courseLaps);
            text(0x38, y + 0x5E, buf, D_800BCE2E_textClut);
        }
        func_80124588(buf, D_80140268, D_800BCE14[j]);
        text(0x30, y2 + 0x68, buf, D_800BCE2E_textClut);
    }
    func_80127F58(ot, &D_8015F228_textDrawModes[D_800BCE98_bufIdx]);
    func_80127F58(ot, &D_80141D58_courseMapSprites[D_800BCE98_bufIdx]);
    func_80127F58(ot, &D_80144E28_courseMapDrawModes[D_800BCE98_bufIdx]);
}
