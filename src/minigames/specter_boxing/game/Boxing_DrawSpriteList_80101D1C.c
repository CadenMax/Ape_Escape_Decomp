// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetDrawMode
#define DECLARES_D_80135EA0_textures
#include "ctx.h"
#include "libgpu.h"
#include "sprt.h"
#include "boxing.h"
#include "mini2_sprt.h"

// Declared as taking p as SPRT * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int dfe,
// int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(SPRT *, s32, s32, s32, s32);

// Declared as `u16 D_80135EA0_textures[]` (boxing.h declares `Tex D_80135EA0_textures[]`): the shipped code in this
// file needs it.
// D_80135EA0_textures is a Tex array (boxing.h); this drawer reads an entry as eight halfwords (t[0] tpage, t[1] clut,
// t[2] / t[3] image size, t[4] uv0): Tex member reads schedule differently in the bytes
// 0x24 Tex entries, 0x80135EA0-0x801360E0: it runs past the end of the file image, so C cannot place it as one object
extern u16 D_80135EA0_textures[];

void Boxing_DrawSpriteList_80101D1C(s16 *rec) {
    u16 *t;
    s16 w;
    s16 h;
    s16 px;
    u16 x;
    u16 y;

    for (;;) {
        x = rec[0];

        if (rec[0] == 0) {
            break;
        }

        t = &D_80135EA0_textures[rec[2] * 8];
        w = (s16)t[2] * (4 >> ((t[0] >> 7) & 3));
        h = t[3];
        y = rec[1];
        px = x;

        if ((s16)x < 0) {
            px = (x & 0x7FFF) - (w >> 1);
        }

        if ((s16)y < 0) {
            y = (y & 0x7FFF) - (h >> 1);
        }

        D_80135D28_primCursor->code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
        setlen(D_80135D28_primCursor, 4);
        D_80135D28_primCursor->x0 = px;
        D_80135D28_primCursor->y0 = y;
        D_80135D28_primCursor->u0 = t[4];
        D_80135D28_primCursor->v0 = t[4] >> 8;

        if (rec[3] < 0) {
            rec += 4;
            D_80135D28_primCursor->w = w;
            D_80135D28_primCursor->h = h;
        } else {
            D_80135D28_primCursor->u0 += rec[3];
            D_80135D28_primCursor->v0 += rec[4];
            D_80135D28_primCursor->w = rec[5];
            D_80135D28_primCursor->h = rec[6];
            rec += 7;
        }

        D_80135D28_primCursor->clut = t[1];
        AddPrim(D_80135D50_hudOt + 0xD, D_80135D28_primCursor);
        D_80135D28_primCursor++;
        SetDrawMode(D_80135D28_primCursor, 0, 1, (s16)t[0], 0);
        AddPrim(D_80135D50_hudOt + 0xD, D_80135D28_primCursor);
        D_80135D28_primCursor = (SPRT *)((DR_MODE *)D_80135D28_primCursor + 1);
    }
}
