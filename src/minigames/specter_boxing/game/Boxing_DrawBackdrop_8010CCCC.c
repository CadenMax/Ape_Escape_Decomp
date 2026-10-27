#include "ctx.h"
#include "libgpu.h"
#include "mini2_sprt.h"

extern Tex D_80136000_backdropTex;
extern u32 *D_80135D50_hudOt;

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
