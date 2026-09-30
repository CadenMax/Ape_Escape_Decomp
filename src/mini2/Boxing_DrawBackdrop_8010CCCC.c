#include "ctx.h"
#include "mini2_sprt.h"

extern Tex D_80136000;
extern s32 D_800BCE4C;

void Boxing_DrawBackdrop_8010CCCC(void) {
    s16 x;
    s16 y;
    Tex *t;

    t = &D_80136000;
    for (y = -0x10; y < 0x100; y += 0x80) {
        for (x = -0x20 - (y & 0x80); x < 0x140; x += 0x100) {
            D_800BCE24->code = 0x65;
            D_800BCE24->len = 4;
            D_800BCE24->w = 0x100;
            D_800BCE24->x0 = x;
            D_800BCE24->y0 = y;
            D_800BCE24->h = 0x80;
            D_800BCE24->u0 = t->unk8;
            D_800BCE24->v0 = t->unk8 >> 8;
            D_800BCE24->clut = t->unk2;
            func_8011C3C8(D_800BCE4C, D_800BCE24);
            D_800BCE24++;
        }
    }
    func_8011C468(D_800BCE24, 0, 0, t->unk0, 0);
    func_8011C3C8(D_800BCE4C, D_800BCE24);
    D_800BCE24 = (Sprt *)((u8 *)D_800BCE24 + 0xC);
}
