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

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern Tex D_80136000_backdropTex;

void Boxing_DrawBackdrop_8010CCCC(void) {
    s16 x;
    s16 y;
    Tex *t;

    t = &D_80136000_backdropTex;

    for (y = -0x10; y < 0x100; y += 0x80) {
        for (x = -0x20 - (y & 0x80); x < 0x140; x += 0x100) {
            D_80135D28_primCursor->code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
            D_80135D28_primCursor->len = 4;
            D_80135D28_primCursor->w = 0x100;
            D_80135D28_primCursor->x0 = x;
            D_80135D28_primCursor->y0 = y;
            D_80135D28_primCursor->h = 0x80;
            D_80135D28_primCursor->u0 = t->uv0;
            D_80135D28_primCursor->v0 = t->uv0 >> 8;
            D_80135D28_primCursor->clut = t->clut;
            AddPrim(D_80135D50_hudOt, D_80135D28_primCursor);
            D_80135D28_primCursor++;
        }
    }

    SetDrawMode(D_80135D28_primCursor, 0, 0, t->tpage, 0);
    AddPrim(D_80135D50_hudOt, D_80135D28_primCursor);
    D_80135D28_primCursor = (Sprt *)((DR_MODE *)D_80135D28_primCursor + 1);
}
