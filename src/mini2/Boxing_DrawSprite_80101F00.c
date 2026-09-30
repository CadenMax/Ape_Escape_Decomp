#include "ctx.h"
#include "mini2_sprt.h"

extern u16 D_80135EA0[];

void Boxing_DrawSprite_80101F00(s32 ctx, s16 x, s16 y, s16 idx) {
    u16 *t = &D_80135EA0[idx * 8];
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
    D_800BCE24->code = 0x65;
    D_800BCE24->len = 4;
    D_800BCE24->x0 = xx;
    D_800BCE24->y0 = yy;
    D_800BCE24->u0 = t[4];
    D_800BCE24->v0 = t[4] >> 8;
    D_800BCE24->w = w;
    D_800BCE24->h = h;
    D_800BCE24->clut = t[1];
    func_8011C3C8(ctx, D_800BCE24);
    D_800BCE24++;
    func_8011C468(D_800BCE24, 0, 1, (s16)t[0], 0);
    func_8011C3C8(ctx, D_800BCE24);
    D_800BCE24 = (Sprt *)((u8 *)D_800BCE24 + 0xC);
}
