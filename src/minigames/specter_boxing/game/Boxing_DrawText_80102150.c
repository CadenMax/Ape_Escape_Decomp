// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_AddPrim
#define DECLARES_SetDrawMode
#include "ctx.h"
#include "libgpu.h"
#include "mini2_sprt.h"

// Declared as unprototyped (no argument conversions) (Sony's declaration in libgpu.h: void AddPrim(void *ot, void *p)):
// the shipped code in this file needs it.
extern void AddPrim();

// Declared as unprototyped (no argument conversions) (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int
// dfe, int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode();

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80135CF8_textBoxX0 = 0;
s16 D_80135CFA_textBoxY0 = 0;
s16 D_80135CFC_textBoxX1 = 0;
s16 D_80135CFE_textBoxY1 = 0;

typedef struct Glyph {
    u8 x;                               // s8 x offset from the pen
    u8 y;                               // s8 y offset
    u16 uv;                             // u | v << 8 added to the font uv
    u8 w;                               // glyph width (pen advances w + 1)
    u8 h;                               // glyph height
} Glyph;

typedef struct {
    u8 tag[3];
    u8 len;
    s32 rgbc;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Tile;

extern s16 Boxing_TextWidth_80102034(u16 *, Glyph *);

void Boxing_DrawText_80102150(u16 *s, s32 ot, Glyph *g, s16 uv, s16 clut, s16 tpage) {
    u16 *start = s;
    u16 c;
    s16 x;
    s16 y;
    s16 cl;
    s16 sc;
    s32 idx;
    s16 x0;
    s16 y0;
    Glyph *gl;

    x = y = 0;
    cl = clut;
    c = *s++;
    while ((s16)c != -1) {
        switch ((s16)c & 0xFFF0) {
        case 0xFF00:
            x = s[0];
            y = s[1];
            s += 2;

            switch (x & 0xC000) {
            case 0x8000:
                x = (x & 0x3FFF) - (Boxing_TextWidth_80102034(s, g) >> 1);
                break;
            case 0x4000:
                x = (x & 0x3FFF) - Boxing_TextWidth_80102034(s, g);
                break;
            }
        case 0xFF10:
            cl = clut + (c & 0xF);
            break;
        case 0xFF20:
            setlen(D_80135D28_primCursor, 3);
            *(s32 *)&D_80135D28_primCursor->r0 = 0x62000000;
            ((Tile *)D_80135D28_primCursor)->x = s[0];
            ((Tile *)D_80135D28_primCursor)->y = s[1];
            ((Tile *)D_80135D28_primCursor)->w = s[2];
            ((Tile *)D_80135D28_primCursor)->h = s[3];
            s += 4;
            AddPrim(ot, D_80135D28_primCursor);
            D_80135D28_primCursor = (SPRT *)((u8 *)D_80135D28_primCursor + sizeof(Tile));
            break;
        case 0xFF30:
            if ((s16)c == (s16)0xFF30) {
                D_80135CFC_textBoxX1 = x;
                D_80135CF8_textBoxX0 = x;
                D_80135CFE_textBoxY1 = y;
                D_80135CFA_textBoxY0 = y;
            } else {
                setlen(D_80135D28_primCursor, 3);
                *(s32 *)&D_80135D28_primCursor->r0 = 0x62000000;
                ((Tile *)D_80135D28_primCursor)->x = D_80135CF8_textBoxX0;
                ((Tile *)D_80135D28_primCursor)->y = D_80135CFA_textBoxY0;
                ((Tile *)D_80135D28_primCursor)->w = D_80135CFC_textBoxX1 - D_80135CF8_textBoxX0;
                ((Tile *)D_80135D28_primCursor)->h = D_80135CFE_textBoxY1 - D_80135CFA_textBoxY0;
                AddPrim(ot, D_80135D28_primCursor);
                D_80135D28_primCursor = (SPRT *)((u8 *)D_80135D28_primCursor + sizeof(Tile));
            }
            break;
        case 0xFF50:
            s += c & 0xF;
            break;
        case 0xFF40:
            c = start[c & 0xF];
        default:
            sc = c;
            idx = sc - 0x20;
            gl = &g[idx];

            if (sc == 0) {
                x += gl->w + 1;
            } else {
                x0 = x + (s8)gl->x;
                y0 = y + (s8)gl->y;
                D_80135D28_primCursor->code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
                setlen(D_80135D28_primCursor, 4);
                D_80135D28_primCursor->x0 = x0;
                D_80135D28_primCursor->y0 = y0;
                *(u16 *)&D_80135D28_primCursor->u0 = uv + gl->uv;
                D_80135D28_primCursor->w = gl->w;
                D_80135D28_primCursor->h = gl->h;
                D_80135D28_primCursor->clut = cl;
                AddPrim(ot, D_80135D28_primCursor);
                D_80135D28_primCursor++;
                x = gl->w + x0 + 1;
            }

            if (D_80135CFA_textBoxY0 > y - 1) {
                D_80135CFA_textBoxY0 = y - 1;
            }

            if (D_80135CFE_textBoxY1 < y + 0x11) {
                D_80135CFE_textBoxY1 = y + 0x11;
            }
            break;
        }

        if (D_80135CF8_textBoxX0 > x - 2) {
            D_80135CF8_textBoxX0 = x - 2;
        }

        if (D_80135CFC_textBoxX1 < x + 2) {
            D_80135CFC_textBoxX1 = x + 2;
        }

        c = *s++;
    }

    SetDrawMode(D_80135D28_primCursor, 0, 1, tpage, 0);
    AddPrim(ot, D_80135D28_primCursor);
    D_80135D28_primCursor = (SPRT *)((DR_MODE *)D_80135D28_primCursor + 1);
}
