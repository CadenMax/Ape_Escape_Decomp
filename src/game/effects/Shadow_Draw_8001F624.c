#include "ctx.h"
#include "game.h"

// Memory-operand forms (offsets folded into the lwc2/swc2), gte_extra.h style
#define gte_ldv2_m( r0 ) __asm__ volatile (                     \
        "lwc2   $4, %0;"                                        \
        "lwc2   $5, %1"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ) )

#define gte_ldv01_m( r0, r1 ) __asm__ volatile (                \
        "lwc2   $0, %0;"                                        \
        "lwc2   $1, %1;"                                        \
        "lwc2   $2, %2;"                                        \
        "lwc2   $3, %3"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ),                     \
          "m"( (r1)->vx ), "m"( (r1)->vz ) )

#define gte_stsxy3_m( r0, r1, r2 ) __asm__ volatile (           \
        "swc2   $12, %0;"                                       \
        "swc2   $13, %1;"                                       \
        "swc2   $14, %2"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ),         \
          "=m"( *(long *)(r2) ) )

#define gte_stsxy02_m( r0, r1 ) __asm__ volatile (              \
        "swc2   $12, %0;"                                       \
        "swc2   $14, %1"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ) )

#define gte_stsxy0_m( r0 ) __asm__ volatile (                   \
        "swc2   $12, %0"                                        \
        : "=m"( *(long *)(r0) ) )

#define gte_stsxy1_m( r0 ) __asm__ volatile (                   \
        "swc2   $13, %0"                                        \
        : "=m"( *(long *)(r0) ) )

typedef struct {
    MATRIX m;
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    SVECTOR e;
} Work;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u32 xy0;
    u16 uv0;
    u16 clut;
    u32 xy1;
    u16 uv1;
    u16 tpage;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

static inline void addp(u32 *ot0, s32 z, void *p) {
    u32 *ot = &ot0[z];
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

void Shadow_Draw_8001F624(s32 *pos, s32 floorY, s32 size, s32 rot) {
    Work *w;
    PolyFT4 *p;
    s32 d;
    s32 n;
    s32 otz;

    w = (Work *)0x1F800280;

    if (floorY < pos[1]) {
        return;
    }

    d = floorY - pos[1];
    if (d != 0) {
        size -= d / 20;
    }

    if (size <= 0) {
        return;
    }

    w->a.vx = 0;
    w->a.vy = 0;
    w->a.vz = 0x1000;
    w->b.vx = -(rot << 16 >> 16);
    w->b.vy = 0x200;
    w->b.vz = -(rot >> 16);
    Matrix_FromDirYAxis_80014AA4(&w->a, &w->b, &w->m, 0);
    w->m.t[0] = pos[0];
    w->m.t[1] = floorY;
    w->m.t[2] = pos[2];
    CompMatrix(&D_800E7980_viewMatrix, &w->m, &w->m);
    SetRotMatrix(&w->m);
    SetTransMatrix(&w->m);
    w->c.vx = 0;
    w->c.vy = 0;
    w->c.vz = 0;
    gte_ldv2_m(&w->c);
    n = -size;
    w->a.vx = n;
    w->a.vy = 0;
    w->a.vz = size;
    w->b.vx = size;
    w->b.vy = 0;
    w->b.vz = size;
    gte_ldv01_m(&w->a, &w->b);
    w->d.vx = size;
    w->d.vy = 0;
    w->d.vz = n;
    gte_rtpt_b();
    p = D_800EC410_game.prim;
    w->e.vx = n;
    w->e.vy = 0;
    w->e.vz = n;
    gte_ReadSZ3(otz);
    otz >>= 2;

    if ((u32)(otz - 1) >= 0x800) {
        return;
    }

    gte_stsxy3_m(&p[0].xy0, &p[0].xy1, &p[0].xy2);
    gte_stsxy02_m(&p[1].xy0, &p[1].xy1);
    gte_ldv01_m(&w->d, &w->e);
    ((u8 *)p)[3] = 9;
    p->code = 0x2F;
    gte_rtpt_b();
    p->uv0 = 0x40E0;
    p->uv1 = 0x40FF;
    p->uv2 = 0x4FEF;
    p->uv3 = 0x5FFF;
    p->clut = 0x3D3F;
    p->tpage = 0x4F;
    gte_stsxy0_m(&p->xy3);
    addp(D_800EC410_game.ot, otz, p);
    p++;
    gte_stsxy0_m(&p->xy3);
    gte_stsxy1_m(&p->xy2);
    ((u8 *)p)[3] = 9;
    p->code = 0x2F;
    p->uv0 = 0x40E0;
    p->uv1 = 0x4FEF;
    p->uv2 = 0x5FE0;
    p->uv3 = 0x5FFF;
    p->clut = 0x3D3F;
    p->tpage = 0x4F;
    addp(D_800EC410_game.ot, otz, p);
    p++;
    D_800EC410_game.prim = p;
}
