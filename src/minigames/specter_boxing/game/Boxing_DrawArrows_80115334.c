// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_AddPrim
#define DECLARES_SetDrawMode
#define DECLARES_D_80135D28_primCursor
#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern Tex D_80136060_arrowTex; // D_80135EA0_textures[28]

typedef struct {
    u8 tag0;
    u8 tag1;
    u8 tag2;
    u8 len;
    u32 rgbc;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
} Spr;

// Declared as `Spr *D_80135D28_primCursor` (mini2_sprt.h declares `SPRT *D_80135D28_primCursor`): the shipped code in
// this file needs it.
extern Spr *D_80135D28_primCursor;

// Declared as taking ot as s32 and p as Spr * (Sony's declaration in libgpu.h: void AddPrim(void *ot, void *p)): the
// shipped code in this file needs it.
extern void AddPrim(s32, Spr *);

// Declared as taking p as Spr * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int dfe,
// int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(Spr *, s32, s32, s32, s32);

void Boxing_DrawArrows_80115334(RECT *o, s32 ot, u16 flags) {
    Tex *t;
    s32 y;

    t = &D_80136060_arrowTex;
    y = (u16)o->y + (o->h >> 1) - 9;

    if (flags & 1) {
        D_80135D28_primCursor->rgbc = 0x64008070;
        D_80135D28_primCursor->len = 4;
        D_80135D28_primCursor->x0 = (u16)o->x - 0x1A;
        D_80135D28_primCursor->w = 0xC;
        D_80135D28_primCursor->y0 = y;
        D_80135D28_primCursor->h = 0x12;
        D_80135D28_primCursor->u0 = t->uv0;
        D_80135D28_primCursor->v0 = t->uv0 >> 8;
        D_80135D28_primCursor->clut = t->clut;
        AddPrim(ot, D_80135D28_primCursor);
        D_80135D28_primCursor++;
    }

    if (flags & 2) {
        D_80135D28_primCursor->rgbc = 0x64008070;
        D_80135D28_primCursor->len = 4;
        D_80135D28_primCursor->x0 = (u16)o->x + (u16)o->w + 0xE;
        D_80135D28_primCursor->w = 0xC;
        D_80135D28_primCursor->y0 = y;
        D_80135D28_primCursor->h = 0x12;
        D_80135D28_primCursor->u0 = t->uv0 + 0xC;
        D_80135D28_primCursor->v0 = t->uv0 >> 8;
        D_80135D28_primCursor->clut = t->clut;
        AddPrim(ot, D_80135D28_primCursor);
        D_80135D28_primCursor++;
    }

    SetDrawMode(D_80135D28_primCursor, 0, 0, t->tpage, 0);
    AddPrim(ot, D_80135D28_primCursor);
    D_80135D28_primCursor = (Spr *)((DR_MODE *)D_80135D28_primCursor + 1);
}
