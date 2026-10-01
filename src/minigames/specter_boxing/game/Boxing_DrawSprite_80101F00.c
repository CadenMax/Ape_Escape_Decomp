#include "ctx.h"
#include "mini2_sprt.h"

extern u16 D_80135EA0_textures[];

void Boxing_DrawSprite_80101F00(s32 ctx, s16 x, s16 y, s16 idx) {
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
    D_800BCE24_primCursor->code = 0x65;
    D_800BCE24_primCursor->len = 4;
    D_800BCE24_primCursor->x0 = xx;
    D_800BCE24_primCursor->y0 = yy;
    D_800BCE24_primCursor->u0 = t[4];
    D_800BCE24_primCursor->v0 = t[4] >> 8;
    D_800BCE24_primCursor->w = w;
    D_800BCE24_primCursor->h = h;
    D_800BCE24_primCursor->clut = t[1];
    func_8011C3C8(ctx, D_800BCE24_primCursor);
    D_800BCE24_primCursor++;
    func_8011C468(D_800BCE24_primCursor, 0, 1, (s16)t[0], 0);
    func_8011C3C8(ctx, D_800BCE24_primCursor);
    D_800BCE24_primCursor = (Sprt *)((u8 *)D_800BCE24_primCursor + 0xC);
}
