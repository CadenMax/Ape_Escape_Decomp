#include "ctx.h"
#include "libgpu.h"
#include "mini2_sprt.h"

extern s32 D_8012C504_bannerLists[];
extern s16 D_80135D0E_bannerTimer;
extern s32 D_80135D10_bannerSprites;
// D_80135EA0_textures is a Tex array (boxing.h); this drawer reads an entry as eight halfwords (t[0] tpage, t[1] clut,
// t[2] / t[3] image size, t[4] uv0): Tex member reads schedule differently in the bytes
extern u16 D_80135EA0_textures[];
extern void Boxing_DrawSpriteList_80101D1C(s32);

void Boxing_ShowBanner_80104A04(s16 idx, s16 val) {
    D_80135D0E_bannerTimer = val;
    D_80135D10_bannerSprites = D_8012C504_bannerLists[idx];
}

void Boxing_DrawBanner_80104A2C(s16 flag) {
    if (D_80135D0E_bannerTimer != 0) {
        if (flag != 0) {
            D_80135D0E_bannerTimer--;
        }

        Boxing_DrawSpriteList_80101D1C(D_80135D10_bannerSprites);
    }
}

void Boxing_DrawSpriteFlags_80104A6C(s32 ot, s16 x, s16 y, s16 idx, u16 code) {
    u16 *t = &D_80135EA0_textures[idx * 8];
    s16 w;
    s16 h;
    s16 px;
    s16 py;

    w = (s16)t[2] * (4 >> ((t[0] >> 7) & 3));
    h = t[3];
    px = x;
    py = y;

    if (x < 0) {
        px = (x & 0x7FFF) - (w >> 1);
    }

    if (y < 0) {
        py = (y & 0x7FFF) - (h >> 1);
    }

    D_80135D28_primCursor->code = code | 0x64;
    D_80135D28_primCursor->len = 4;
    D_80135D28_primCursor->x0 = px;
    D_80135D28_primCursor->y0 = py;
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
