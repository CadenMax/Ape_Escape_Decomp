#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

typedef struct {
    SVECTOR a[4];
    SVECTOR b[4];
} Quad8;

extern Game D_800EC410_game;
extern Quad8 D_8013C560_zoomCorners;
extern MATRIX D_800AF180_aspectMatrix;
extern s32 D_8013C5A4_zoomCapture;

extern void func_800A3820(void *, s32, s32);
extern void func_80031850(MATRIX *, MATRIX *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_8002B3A0(void *, Rect *, s32, s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

static inline void addb(OtBuf *b, void *p) { addp(&b->ot[1], p); }
static inline void addc(u32 *ot, void *p) { addp(ot + 1, p); }

void Cutscene_CmdZoomScreen_80139244(s32 cmd, s32 *args) {
    Rect r2;
    Rect r;
    MATRIX m;
    Quad8 q;
    s32 scale;
    s32 i;
    PolyFT4 *p;
    Game *g;

    if (cmd) {
        scale = *args;
    } else {
        scale = *args;
    }
    r.x = 0;
    r.y = D_800EC410_game.db[D_800EC410_game.bufIdx].disp.disp.y;
    r.w = 0x180;
    r.h = 0x100;
    r2 = r;
    m.m[0][0] = scale;
    m.m[0][1] = 0;
    m.m[0][2] = 0;
    m.m[1][0] = 0;
    m.m[1][1] = scale;
    m.m[1][2] = 0;
    m.m[2][0] = 0;
    m.m[2][1] = 0;
    m.m[2][2] = scale;
    func_800A3820(m.t, 0, 0xC);
    q = D_8013C560_zoomCorners;
    func_80031850(&D_800AF180_aspectMatrix, &m, &m);
    for (i = 3; i >= 0; i--) {
        func_800300D0(&m, &q.a[i], &q.a[i]);
        q.a[i].vx += 0xC0;
        q.a[i].vy += 0x80;
    }
    g = &D_800EC410_game;
    p = (PolyFT4 *)g->prim;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = q.a[0].vx;
    p->y0 = q.a[0].vy;
    p->x1 = q.a[1].vx;
    p->y1 = q.a[1].vy;
    p->x2 = q.a[2].vx;
    p->y2 = q.a[2].vy;
    p->x3 = q.a[3].vx;
    p->y3 = q.a[3].vy;
    p->u0 = 0;
    p->v0 = 0x1E;
    p->u1 = 0xBF;
    p->v1 = 0x1E;
    p->u2 = 0;
    p->v2 = 0xE1;
    p->u3 = 0xBF;
    p->v3 = 0xE1;
    p->tpage = 0x10A;
    g = (Game *)((u8 *)g - -(g->bufIdx * sizeof(OtBuf)));
    addp(&g->db[0].ot[1], p);
    p++;
    for (i = 3; i >= 0; i--) {
        func_800300D0(&m, &q.b[i], &q.b[i]);
        q.b[i].vx += 0xC0;
        q.b[i].vy += 0x80;
    }
    p->len = 9;
    p->code = 0x2D;
    p->x0 = q.b[0].vx;
    p->y0 = q.b[0].vy;
    p->x1 = q.b[1].vx;
    p->y1 = q.b[1].vy;
    p->x2 = q.b[2].vx;
    p->y2 = q.b[2].vy;
    p->x3 = q.b[3].vx;
    p->y3 = q.b[3].vy;
    p->u0 = 0;
    p->v0 = 0x1E;
    p->u1 = 0xBF;
    p->v1 = 0x1E;
    p->u2 = 0;
    p->v2 = 0xE1;
    p->u3 = 0xBF;
    p->v3 = 0xE1;
    p->tpage = 0x10D;
    addb((OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p++;
    ((PolyF4 *)p)->len = 5;
    ((PolyF4 *)p)->code = 0x28;
    ((PolyF4 *)p)->r0 = 1;
    ((PolyF4 *)p)->g0 = 1;
    ((PolyF4 *)p)->b0 = 1;
    ((PolyF4 *)p)->x0 = 0;
    ((PolyF4 *)p)->y0 = 0;
    ((PolyF4 *)p)->x1 = 0x180;
    ((PolyF4 *)p)->y1 = 0;
    ((PolyF4 *)p)->x2 = 0;
    ((PolyF4 *)p)->y2 = 0x100;
    ((PolyF4 *)p)->x3 = 0x180;
    ((PolyF4 *)p)->y3 = 0x100;
    addb((OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    D_800EC410_game.prim = (u8 *)p + sizeof(PolyF4);
    if (D_8013C5A4_zoomCapture != 0) {
        D_8013C5A4_zoomCapture = 0;
        func_8002B3A0((u8 *)p + sizeof(PolyF4), &r2, 0x280, 0);
        addb((OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, (u8 *)p + sizeof(PolyF4));
    }
}
