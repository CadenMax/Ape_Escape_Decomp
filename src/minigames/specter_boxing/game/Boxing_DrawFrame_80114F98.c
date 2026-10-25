#include "ctx.h"
#include "libgpu.h"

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

extern u8 *D_80135D28_primCursor;
extern u32 D_8012EEB8_frameColors[];
extern void AddPrim(void *, void *);
extern void SetLineF3(void *);
extern void SetDrawMode(void *, s32, s32, s32, s32);

void Boxing_DrawFrame_80114F98(RECT *r, void *ot, u16 flags) {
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
        AddPrim(ot, t);
        D_80135D28_primCursor += sizeof(Tile);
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
        AddPrim(ot, t);
        D_80135D28_primCursor += sizeof(Tile);
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x - 10;
        t->y = r->y + r->h + 2;
        t->w = r->w + 20;
        t->h = 1;
        AddPrim(ot, t);
        D_80135D28_primCursor += sizeof(Tile);
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x - 10;
        t->y = r->y - 2;
        t->w = 4;
        t->h = r->h + 4;
        AddPrim(ot, t);
        D_80135D28_primCursor += sizeof(Tile);
        ((Tile *)D_80135D28_primCursor)->len = 3;
        t = (Tile *)D_80135D28_primCursor;
        t->rgbc = c2;
        t->x = r->x + r->w + 6;
        t->y = r->y - 2;
        t->w = 4;
        t->h = r->h + 4;
        AddPrim(ot, t);
        D_80135D28_primCursor += sizeof(Tile);
    }

    if (flags & 4) {
        SetLineF3(D_80135D28_primCursor);
        l = (LineF3 *)D_80135D28_primCursor;
        l->rgbc = 0x48000000;
        l->x0 = r->x - 11;
        l->y0 = l->y1 = r->y - 4;
        l->x1 = l->x2 = r->x + r->w + 10;
        l->y2 = r->y + r->h + 3;
        AddPrim(ot, l);
        D_80135D28_primCursor += sizeof(LineF3);
        SetLineF3(D_80135D28_primCursor);
        l = (LineF3 *)D_80135D28_primCursor;
        l->rgbc = 0x48000000;
        l->x0 = l->x1 = r->x - 11;
        l->y0 = r->y - 4;
        l->x2 = r->x + r->w + 10;
        l->y1 = l->y2 = r->y + r->h + 3;
        AddPrim(ot, l);
        D_80135D28_primCursor += sizeof(LineF3);
    }

    SetDrawMode(D_80135D28_primCursor, 0, 1, 5, 0);
    AddPrim(ot, D_80135D28_primCursor);
    D_80135D28_primCursor += sizeof(DR_MODE);
}
