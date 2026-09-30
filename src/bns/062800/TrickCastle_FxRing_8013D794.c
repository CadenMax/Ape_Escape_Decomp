#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 c3;
    u32 xy3;
} PolyG4;

typedef struct {
    Tag tag;
    u32 code;
} Tpage;

typedef struct {
    s16 x, y, z;
    u8 pad6[0x10 - 6];
    s8 size;
} Ring;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern int func_8002FC40(int);
extern int func_8002FB70(int);

void TrickCastle_FxRing_8013D794(Ring *r) {
    u32 c;
    u32 cc;
    u32 xy[4];
    SVECTOR v;
    u32 sxy;
    s32 otz;
    s32 cx, cy;
    s32 r1, r2;
    s32 i;
    s32 a;
    s32 b;
    s32 x;
    PolyG4 *p;
    Tpage *t;
    Tag *ot;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    v.vx = r->x;
    v.vy = r->y;
    v.vz = r->z;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&sxy);
    gte_stszotz(&otz);
    cx = sxy & 0xFFFF;
    cy = sxy >> 16;
    if ((u32)(otz - 1) < 0xFFF) {
        c = 0x404040;
        cc = 0x3B000000;
        i = 16;
        r1 = r->size << 4;
        r2 = r1 + 16;
        p = (PolyG4 *)D_800EC410_game.prim;
        ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        do {
            b = (i - 1) << 8;
            a = i << 8;
            x = ((func_8002FC40(a) * r1) >> 12) + cx;
            xy[0] = ((((func_8002FB70(a) * r1) >> 12) + cy) << 16) | x;
            x = ((func_8002FC40(a) * r2) >> 12) + cx;
            xy[1] = ((((func_8002FB70(a) * r2) >> 12) + cy) << 16) | x;
            x = ((func_8002FC40(b) * r1) >> 12) + cx;
            xy[2] = ((((func_8002FB70(b) * r1) >> 12) + cy) << 16) | x;
            x = ((func_8002FC40(b) * r2) >> 12) + cx;
            xy[3] = ((((func_8002FB70(b) * r2) >> 12) + cy) << 16) | x;
            p->tag.len = 8;
            p->c0 = cc;
            p->xy0 = xy[0];
            p->c1 = c;
            p->xy1 = xy[1];
            p->c2 = 0;
            p->xy2 = xy[2];
            p->c3 = c;
            p->xy3 = xy[3];
            p->tag.addr = ot[otz].addr;
            ot[otz].addr = (u32)p;
            p++;
            i--;
        } while (i > 0);
        { Tag *o2 = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        D_800EC410_game.prim = (u8 *)p;
        t = (Tpage *)D_800EC410_game.prim;
        t->tag.len = 1;
        t->code = 0xE1000240;
        t->tag.addr = o2[otz].addr;
        o2[otz].addr = (u32)t; }
        D_800EC410_game.prim = (u8 *)(t + 1);
    }
}
