#include "ctx.h"
#include "game.h"

//  Memory-operand forms of gte_ldv3 / gte_stsxy3 (offsets folded into the
// lwc2/swc2), same idea as gte_ldv0_m / gte_stsxy_m in gte_extra.h
#define gte_ldv3_m( r0, r1, r2 ) __asm__ volatile (             \
        "lwc2   $0, %0;"                                        \
        "lwc2   $1, %1;"                                        \
        "lwc2   $2, %2;"                                        \
        "lwc2   $3, %3;"                                        \
        "lwc2   $4, %4;"                                        \
        "lwc2   $5, %5"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ),                     \
          "m"( (r1)->vx ), "m"( (r1)->vz ),                     \
          "m"( (r2)->vx ), "m"( (r2)->vz ) )

#define gte_stsxy3_m( r0, r1, r2 ) __asm__ volatile (           \
        "swc2   $12, %0;"                                       \
        "swc2   $13, %1;"                                       \
        "swc2   $14, %2"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ),         \
          "=m"( *(long *)(r2) ) )

typedef struct {
    SVECTOR a;
    SVECTOR b;
    s32 life;
} TrailPt;

typedef struct {
    s32 head;
    TrailPt pt[12];
} Trail;

typedef struct {
    u32 tag;
    u32 tpage;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 rgb1;
    u32 xy1;
    u32 rgb2;
    u32 xy2;
    u32 rgb3;
    u32 xy3;
} PolyG4T;

extern Trail D_800B8B70_trail;
extern Game D_800EC410_game;
extern PolyG4T *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

void Trail_Draw_8001F974(void) {
    TrailPt *e;
    TrailPt *n;
    PolyG4T *p;
    u32 *ot;
    s32 idx;
    s32 h;
    s32 life;

    h = D_800B8B70_trail.head;
    e = &D_800B8B70_trail.pt[h];
    idx = h;

    if (e->life <= 0) {
        return;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot;

    while (e->life > 0) {
        n = &D_800B8B70_trail.pt[(idx + 11) % 12];
        if (n->life <= 0) {
            if (e->life < 0x40) {
                e->life = 0;
            }
            break;
        }

        gte_ldv3_m(&e->a, &e->b, &n->a);
        gte_rtpt();
        life = e->life;
        *(u32 *)&p->r0 = life << 16;

        if (life > 0x10) {
            p->rgb1 = (life - 0x10) << 16;
        } else {
            p->rgb1 = 0;
        }

        if (life > 0x20) {
            p->rgb2 = (life - 0x20) << 16;
        } else {
            p->rgb2 = 0;
        }

        if (life > 0x30) {
            p->rgb3 = (life - 0x30) << 16;
        } else {
            p->rgb3 = 0;
        }

        gte_stsxy3_m(&p->xy0, &p->xy1, &p->xy2);
        gte_ldv0_m(&n->b);
        gte_rtps();
        ((u8 *)p)[3] = 9;
        p->tpage = 0xE1000220;
        p->code = 0x3A;
        addp(ot, p);
        gte_stsxy_m(&p->xy3);
        p++;
        e->life -= 0x20;
        if (e->life <= 0) {
            e->life = 0;
        }

        idx = (idx + 11) % 12;
        e = &D_800B8B70_trail.pt[idx];
    }

    D_800EC414_gamePrim = p;
}
