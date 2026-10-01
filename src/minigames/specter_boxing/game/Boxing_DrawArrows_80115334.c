#include "ctx.h"

typedef struct {
    u8 tag0;
    u8 tag1;
    u8 tag2;
    u8 len;
    u32 rgbc;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
} Spr;

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u8 padA[6];
} Tex;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;
} Box;

extern Spr *D_800BCE24_primCursor;
extern Tex D_80136060_arrowTex;
extern void func_8011C3C8(s32, Spr *);
extern void func_8011C468(Spr *, s32, s32, s32, s32);

void Boxing_DrawArrows_80115334(Box *o, s32 ot, u16 flags) {
    Tex *t;
    s32 y;

    t = &D_80136060_arrowTex;
    y = o->unk2 + (o->unk6 >> 1) - 9;
    if (flags & 1) {
        D_800BCE24_primCursor->rgbc = 0x64008070;
        D_800BCE24_primCursor->len = 4;
        D_800BCE24_primCursor->x0 = o->unk0 - 0x1A;
        D_800BCE24_primCursor->w = 0xC;
        D_800BCE24_primCursor->y0 = y;
        D_800BCE24_primCursor->h = 0x12;
        D_800BCE24_primCursor->u0 = t->unk8;
        D_800BCE24_primCursor->v0 = t->unk8 >> 8;
        D_800BCE24_primCursor->clut = t->unk2;
        func_8011C3C8(ot, D_800BCE24_primCursor);
        D_800BCE24_primCursor++;
    }
    if (flags & 2) {
        D_800BCE24_primCursor->rgbc = 0x64008070;
        D_800BCE24_primCursor->len = 4;
        D_800BCE24_primCursor->x0 = o->unk0 + o->unk4 + 0xE;
        D_800BCE24_primCursor->w = 0xC;
        D_800BCE24_primCursor->y0 = y;
        D_800BCE24_primCursor->h = 0x12;
        D_800BCE24_primCursor->u0 = t->unk8 + 0xC;
        D_800BCE24_primCursor->v0 = t->unk8 >> 8;
        D_800BCE24_primCursor->clut = t->unk2;
        func_8011C3C8(ot, D_800BCE24_primCursor);
        D_800BCE24_primCursor++;
    }
    func_8011C468(D_800BCE24_primCursor, 0, 0, t->unk0, 0);
    func_8011C3C8(ot, D_800BCE24_primCursor);
    D_800BCE24_primCursor = (Spr *)((u8 *)D_800BCE24_primCursor + 0xC);
}
