// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetDrawMode
#define DECLARES_D_80135D28_primCursor
#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

// Declared as taking p as void * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int dfe,
// int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(void *, s32, s32, s32, s32);

// Declared as `u8 *D_80135D28_primCursor` (mini2_sprt.h declares `SPRT *D_80135D28_primCursor`): the shipped code in
// this file needs it.
extern u8 *D_80135D28_primCursor;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
Tex D_80135FB0_nameplateTex = { 0 };

#define SP ((SPRT *)D_80135D28_primCursor)
#define FT ((POLY_FT4 *)D_80135D28_primCursor)

void Boxing_DrawNameplate_80103F14(void *ot, s16 x, s16 y, s16 line) {
    Tex *t = &D_80135FB0_nameplateTex;
    BoxingNameplateGlyph *p = D_8012C8F0_nameplateGlyphs;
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
        SP->code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
        SP->tag = 0x04000000;
        SP->x0 = x + p->x;
        SP->y0 = y + p->y;
        SP->u0 = u + p->u;
        SP->v0 = v + p->v;
        SP->w = p->e.s.w;
        SP->h = p->e.s.h;
        SP->clut = t->clut;
        AddPrim(ot, SP);
        D_80135D28_primCursor += sizeof(SPRT);
        p++;
    }

    SetDrawMode(D_80135D28_primCursor, 0, 1, t->tpage, 0);
    AddPrim(ot, D_80135D28_primCursor);
    D_80135D28_primCursor += sizeof(DR_MODE);
}

void Boxing_DrawNameplateScaled_801040CC(void *ot, s16 x, s16 y, s16 line, s16 scale) {
    Tex *t = &D_80135FB0_nameplateTex;
    BoxingNameplateGlyph *p = D_8012C8F0_nameplateGlyphs;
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
        FT->code = (GPU_CODE_POLY_FT4 | GPU_CODE_SHADE_TEX);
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
        AddPrim(ot, FT);
        D_80135D28_primCursor += sizeof(POLY_FT4);
        p++;
    }
}
