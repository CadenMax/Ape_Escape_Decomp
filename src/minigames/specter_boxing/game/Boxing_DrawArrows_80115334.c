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
    s16 tpage;                          // tpage (TIM tpage | D_8012ECA4_texTpageBits[i]); passed to SetDrawMode
    u16 clut;                           // clut id of the TIM (D_80135D58_timClut)
    s16 imageW;                         // TIM image width in VRAM units (D_80135D66_timImageW)
    u16 imageH;                         // TIM image height (D_80135D5A_timImageH)
    u16 uv0;                            // u | v << 8 of the image corner (D_80135D7C_timUv0)
    u8 padA[6];
} Tex;

typedef struct {
    u16 x;                              // menu rect x
    u16 y;                              // menu rect y
    u16 w;                              // menu rect w
    s16 h;                              // menu rect h
} Box;

extern Spr *D_80135D28_primCursor;
extern Tex D_80136060_arrowTex;
extern void func_8011C3C8(s32, Spr *);
extern void func_8011C468(Spr *, s32, s32, s32, s32);

void Boxing_DrawArrows_80115334(Box *o, s32 ot, u16 flags) {
    Tex *t;
    s32 y;

    t = &D_80136060_arrowTex;
    y = o->y + (o->h >> 1) - 9;
    if (flags & 1) {
        D_80135D28_primCursor->rgbc = 0x64008070;
        D_80135D28_primCursor->len = 4;
        D_80135D28_primCursor->x0 = o->x - 0x1A;
        D_80135D28_primCursor->w = 0xC;
        D_80135D28_primCursor->y0 = y;
        D_80135D28_primCursor->h = 0x12;
        D_80135D28_primCursor->u0 = t->uv0;
        D_80135D28_primCursor->v0 = t->uv0 >> 8;
        D_80135D28_primCursor->clut = t->clut;
        func_8011C3C8(ot, D_80135D28_primCursor);
        D_80135D28_primCursor++;
    }
    if (flags & 2) {
        D_80135D28_primCursor->rgbc = 0x64008070;
        D_80135D28_primCursor->len = 4;
        D_80135D28_primCursor->x0 = o->x + o->w + 0xE;
        D_80135D28_primCursor->w = 0xC;
        D_80135D28_primCursor->y0 = y;
        D_80135D28_primCursor->h = 0x12;
        D_80135D28_primCursor->u0 = t->uv0 + 0xC;
        D_80135D28_primCursor->v0 = t->uv0 >> 8;
        D_80135D28_primCursor->clut = t->clut;
        func_8011C3C8(ot, D_80135D28_primCursor);
        D_80135D28_primCursor++;
    }
    func_8011C468(D_80135D28_primCursor, 0, 0, t->tpage, 0);
    func_8011C3C8(ot, D_80135D28_primCursor);
    D_80135D28_primCursor = (Spr *)((u8 *)D_80135D28_primCursor + 0xC);
}
