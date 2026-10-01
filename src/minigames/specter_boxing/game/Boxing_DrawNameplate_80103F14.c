#include "ctx.h"

typedef struct {
    s16 tpage;                          // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                           // clut id of the TIM (D_800BCE54_timClut)
    s16 imageW;                         // TIM image width in VRAM units (D_800BCE62_timImageW)
    u16 imageH;                         // TIM image height (D_800BCE56_timImageH)
    u16 uv0;                            // u | v << 8 of the image corner (D_800BCE78_timUv0)
    u8 padA[6];
} Tex;

typedef struct {
    u8 x;
    s8 y;
    u8 u;
    u8 v;
    union {
        s16 term;
        struct {
            u8 w;
            u8 h;
        } s;
    } e;
    s16 pad6;
} Glyph;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

extern u8 *D_800BCE24_primCursor;
extern Tex D_80135FB0_nameplateTex;
extern Glyph D_8012C8F0_nameplateGlyphs[];
extern void func_8011C3C8(void *, void *);
extern void func_8011C468(void *, s32, s32, s32, s32);

#define SP ((Sprt *)D_800BCE24_primCursor)
#define FT ((PolyFT4 *)D_800BCE24_primCursor)

void Boxing_DrawNameplate_80103F14(void *ot, s16 x, s16 y, s16 line) {
    Tex *t = &D_80135FB0_nameplateTex;
    Glyph *p = D_8012C8F0_nameplateGlyphs;
    u16 u = t->uv0 & 0xFF;
    u16 v = t->uv0 >> 8;

    while (line != 0) {
        while (*(s16 *)&p->e != 0x202) {
            p++;
        }
        line--;
        p++;
    }
    while (*(s16 *)&p->e != 0x202) {
        SP->code = 0x65;
        SP->tag = 0x04000000;
        SP->x0 = x + p->x;
        SP->y0 = y + p->y;
        SP->u0 = u + p->u;
        SP->v0 = v + p->v;
        SP->w = p->e.s.w;
        SP->h = p->e.s.h;
        SP->clut = t->clut;
        func_8011C3C8(ot, SP);
        D_800BCE24_primCursor += 0x14;
        p++;
    }
    func_8011C468(D_800BCE24_primCursor, 0, 1, t->tpage, 0);
    func_8011C3C8(ot, D_800BCE24_primCursor);
    D_800BCE24_primCursor += 0xC;
}

void func_801040CC(void *ot, s16 x, s16 y, s16 line, s16 scale) {
    Tex *t = &D_80135FB0_nameplateTex;
    Glyph *p = D_8012C8F0_nameplateGlyphs;
    u16 u = t->uv0 & 0xFF;
    u16 v = t->uv0 >> 8;
    s32 a, b, c, d;

    while (line != 0) {
        while (*(s16 *)&p->e != 0x202) {
            p++;
        }
        line--;
        p++;
    }
    while (*(s16 *)&p->e != 0x202) {
        a = p->x * scale;
        b = p->y * scale;
        c = p->e.s.w * scale;
        d = p->e.s.h * scale;
        FT->code = 0x2D;
        FT->tag = 0x09000000;
        FT->x0 = FT->x2 = x + (a >> 8);
        FT->x1 = FT->x3 = FT->x0 + (c >> 8);
        FT->y0 = FT->y1 = y + (b >> 8);
        FT->y2 = FT->y3 = FT->y0 + (d >> 8);
        FT->u0 = FT->u2 = p->u + u;
        FT->u1 = FT->u3 = p->e.s.w + (p->u + u);
        FT->v0 = FT->v1 = p->v + v;
        FT->v2 = FT->v3 = p->e.s.h + (p->v + v);
        FT->tpage = t->tpage;
        FT->clut = t->clut;
        func_8011C3C8(ot, FT);
        D_800BCE24_primCursor += 0x28;
        p++;
    }
}
