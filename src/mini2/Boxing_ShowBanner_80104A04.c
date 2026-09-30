#include "ctx.h"
#include "mini2_sprt.h"

extern s32 D_8012C504_bannerLists[];
extern s16 D_800BCE0A_bannerTimer;
extern s32 D_800BCE0C_bannerSprites;
extern u16 D_80135EA0_textures[];
extern void Boxing_DrawSpriteList_80101D1C(s32);

void Boxing_ShowBanner_80104A04(s16 idx, s16 val) {
    D_800BCE0A_bannerTimer = val;
    D_800BCE0C_bannerSprites = D_8012C504_bannerLists[idx];
}

void func_80104A2C(s16 flag) {
    if (D_800BCE0A_bannerTimer != 0) {
        if (flag != 0) {
            D_800BCE0A_bannerTimer--;
        }
        Boxing_DrawSpriteList_80101D1C(D_800BCE0C_bannerSprites);
    }
}

void func_80104A6C(s32 arg0, s16 x, s16 y, s16 idx, u16 arg4) {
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
    D_800BCE24_primCursor->code = arg4 | 0x64;
    D_800BCE24_primCursor->len = 4;
    D_800BCE24_primCursor->x0 = px;
    D_800BCE24_primCursor->y0 = py;
    D_800BCE24_primCursor->u0 = t[4];
    D_800BCE24_primCursor->v0 = t[4] >> 8;
    D_800BCE24_primCursor->w = w;
    D_800BCE24_primCursor->h = h;
    D_800BCE24_primCursor->clut = t[1];
    func_8011C3C8(arg0, D_800BCE24_primCursor);
    D_800BCE24_primCursor++;
    func_8011C468(D_800BCE24_primCursor, 0, 1, (s16)t[0], 0);
    func_8011C3C8(arg0, D_800BCE24_primCursor);
    D_800BCE24_primCursor = (Sprt *)((u8 *)D_800BCE24_primCursor + 0xC);
}
