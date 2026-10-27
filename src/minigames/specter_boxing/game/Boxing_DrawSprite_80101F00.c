// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_AddPrim
#define DECLARES_SetDrawMode
#define DECLARES_D_80135EA0_textures
#include "ctx.h"
#include "libgpu.h"
#include "mini2_sprt.h"

// Declared as unprototyped (no argument conversions) (Sony's declaration in libgpu.h: void AddPrim(void *ot, void *p)):
// the shipped code in this file needs it.
extern void AddPrim();

// Declared as unprototyped (no argument conversions) (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int
// dfe, int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode();

// Declared as `u16 D_80135EA0_textures[]` (boxing.h declares `Tex D_80135EA0_textures[]`): the shipped code in this
// file needs it.
// D_80135EA0_textures is a Tex array (boxing.h); this drawer reads an entry as eight halfwords (t[0] tpage, t[1] clut,
// t[2] / t[3] image size, t[4] uv0): Tex member reads schedule differently in the bytes
extern u16 D_80135EA0_textures[];

void Boxing_DrawSprite_80101F00(u32 *ot, s16 x, s16 y, s16 idx) {
    u16 *t = &D_80135EA0_textures[idx * 8];
    s32 w;
    s16 h;
    s16 xx;
    s16 yy;

    w = (s16)t[2] * (4 >> ((t[0] >> 7) & 3));
    h = t[3];
    xx = x;
    yy = y;

    if (x < 0) {
        xx = (x & 0x7FFF) - ((s16)w >> 1);
    }

    if (y < 0) {
        yy = (y & 0x7FFF) - (h >> 1);
    }

    D_80135D28_primCursor->code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
    D_80135D28_primCursor->len = 4;
    D_80135D28_primCursor->x0 = xx;
    D_80135D28_primCursor->y0 = yy;
    D_80135D28_primCursor->u0 = t[4];
    D_80135D28_primCursor->v0 = t[4] >> 8;
    D_80135D28_primCursor->w = w;
    D_80135D28_primCursor->h = h;
    D_80135D28_primCursor->clut = t[1];
    AddPrim(ot, D_80135D28_primCursor);
    D_80135D28_primCursor++;
    SetDrawMode(D_80135D28_primCursor, 0, 1, (s16)t[0], 0);
    AddPrim(ot, D_80135D28_primCursor);
    D_80135D28_primCursor = (Sprt *)((DR_MODE *)D_80135D28_primCursor + 1);
}
