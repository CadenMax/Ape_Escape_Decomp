#include "ctx.h"

typedef struct {
    u8 t0, t1, t2, len;
    u32 rgbc;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u8 t0, t1, t2, len;
    u32 rgbc;
    s16 x0, y0, x1, y1, x2, y2;
    u32 pad;
} LineF3;

typedef struct {
    s16 x, y, w, h;
} Rect;

extern u8 *D_80135D28_primCursor;
extern u32 D_8012EEB8_frameColors[];
extern void func_8011C3C8(void *, void *);
extern void func_8011C448(void *);
extern void func_8011C468(void *, s32, s32, s32, s32);

void Boxing_DrawFrame_80114F98(Rect *r, void *ot, u16 flags) {
    u32 col = D_8012EEB8_frameColors[(flags >> 8) & 0xF];
    u32 c2;
    Tile *t;
    LineF3 *l;

    if (flags & 1) {
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = 0x62000000;
        t->x = r->x - 6;
        t->y = r->y - 2;
        t->w = r->w + 12;
        t->h = r->h + 4;
        func_8011C3C8(ot, t);
        D_80135D28_primCursor += 0x10;
    }
    if (flags & 2) {
        c2 = col | 0x60000000;
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x - 10;
        t->y = r->y - 3;
        t->w = r->w + 20;
        t->h = 1;
        func_8011C3C8(ot, t);
        D_80135D28_primCursor += 0x10;
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x - 10;
        t->y = r->y + r->h + 2;
        t->w = r->w + 20;
        t->h = 1;
        func_8011C3C8(ot, t);
        D_80135D28_primCursor += 0x10;
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x - 10;
        t->y = r->y - 2;
        t->w = 4;
        t->h = r->h + 4;
        func_8011C3C8(ot, t);
        D_80135D28_primCursor += 0x10;
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x + r->w + 6;
        t->y = r->y - 2;
        t->w = 4;
        t->h = r->h + 4;
        func_8011C3C8(ot, t);
        D_80135D28_primCursor += 0x10;
    }
    if (flags & 4) {
        func_8011C448(D_80135D28_primCursor);
        l = (LineF3 *)D_80135D28_primCursor;
        l->rgbc = 0x48000000;
        l->x0 = r->x - 11;
        l->y0 = l->y1 = r->y - 4;
        l->x1 = l->x2 = r->x + r->w + 10;
        l->y2 = r->y + r->h + 3;
        func_8011C3C8(ot, l);
        D_80135D28_primCursor += 0x18;
        func_8011C448(D_80135D28_primCursor);
        l = (LineF3 *)D_80135D28_primCursor;
        l->rgbc = 0x48000000;
        l->x0 = l->x1 = r->x - 11;
        l->y0 = r->y - 4;
        l->x2 = r->x + r->w + 10;
        l->y1 = l->y2 = r->y + r->h + 3;
        func_8011C3C8(ot, l);
        D_80135D28_primCursor += 0x18;
    }
    func_8011C468(D_80135D28_primCursor, 0, 1, 5, 0);
    func_8011C3C8(ot, D_80135D28_primCursor);
    D_80135D28_primCursor += 0xC;
}
