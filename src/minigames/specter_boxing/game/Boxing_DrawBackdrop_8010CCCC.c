#include "ctx.h"
#include "mini2_sprt.h"

extern Tex D_80136000_backdropTex;
extern s32 D_800BCE4C_hudOt;

void Boxing_DrawBackdrop_8010CCCC(void) {
    s16 x;
    s16 y;
    Tex *t;

    t = &D_80136000_backdropTex;
    for (y = -0x10; y < 0x100; y += 0x80) {
        for (x = -0x20 - (y & 0x80); x < 0x140; x += 0x100) {
            D_800BCE24_primCursor->code = 0x65;
            D_800BCE24_primCursor->len = 4;
            D_800BCE24_primCursor->w = 0x100;
            D_800BCE24_primCursor->x0 = x;
            D_800BCE24_primCursor->y0 = y;
            D_800BCE24_primCursor->h = 0x80;
            D_800BCE24_primCursor->u0 = t->unk8;
            D_800BCE24_primCursor->v0 = t->unk8 >> 8;
            D_800BCE24_primCursor->clut = t->unk2;
            func_8011C3C8(D_800BCE4C_hudOt, D_800BCE24_primCursor);
            D_800BCE24_primCursor++;
        }
    }
    func_8011C468(D_800BCE24_primCursor, 0, 0, t->unk0, 0);
    func_8011C3C8(D_800BCE4C_hudOt, D_800BCE24_primCursor);
    D_800BCE24_primCursor = (Sprt *)((u8 *)D_800BCE24_primCursor + 0xC);
}
