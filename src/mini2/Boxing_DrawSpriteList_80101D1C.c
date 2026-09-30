#include "ctx.h"
#include "sprt.h"

extern Sprt *D_800BCE24;
extern u16 D_80135EA0[];
extern u8 *D_800BCE4C;
extern void func_8011C3C8(u8 *, Sprt *);
extern void func_8011C468(Sprt *, s32, s32, s32, s32);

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
        t = &D_80135EA0[rec[2] * 8];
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
        D_800BCE24->code = 0x65;
        D_800BCE24->len = 4;
        D_800BCE24->x0 = px;
        D_800BCE24->y0 = y;
        D_800BCE24->u0 = t[4];
        D_800BCE24->v0 = t[4] >> 8;
        if (rec[3] < 0) {
            rec += 4;
            D_800BCE24->w = w;
            D_800BCE24->h = h;
        } else {
            D_800BCE24->u0 += (u8)rec[3];
            D_800BCE24->v0 += (u8)rec[4];
            D_800BCE24->w = rec[5];
            D_800BCE24->h = rec[6];
            rec += 7;
        }
        D_800BCE24->clut = t[1];
        func_8011C3C8(D_800BCE4C + 0x34, D_800BCE24);
        D_800BCE24++;
        func_8011C468(D_800BCE24, 0, 1, (s16)t[0], 0);
        func_8011C3C8(D_800BCE4C + 0x34, D_800BCE24);
        D_800BCE24 = (Sprt *)((u8 *)D_800BCE24 + 0xC);
    }
}
