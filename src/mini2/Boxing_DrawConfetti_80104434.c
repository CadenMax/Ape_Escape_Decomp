#include "ctx.h"

/* SZ3 read, biased by -0x800 and quartered, stored as a short -- local, in
 * the style of inline_n.h's gte_stszotz */
#define gte_stszotz_b800( r0 ) __asm__ volatile (               \
        "mfc2   $12, $19;"                                      \
        "nop;"                                                  \
        "addi   $12, $12, -0x800;"                              \
        "sra    $12, $12, 2;"                                   \
        "sh     $12, 0( %0 )"                                   \
        :                                                       \
        : "r"( r0 )                                             \
        : "$12", "memory" )

typedef struct {
    s16 x, y, z;
    u16 w;
} Part;

typedef struct {
    SVECTOR v[3];
} Tri;

typedef struct {
    u32 tag;
    u32 c0;
    u32 xy0;
    u32 xy1;
    u32 xy2;
} PolyF3;

extern Part D_80146100_confetti[];
extern Tri D_80147470_confettiShapes[];
extern u32 D_8012CC50_confettiColors[];
extern u8 *D_800BCE24_primCursor;

extern void func_8011CD18(s32);
extern void func_8011CCF8(s32, s32);
extern void func_8011CCA8(void *);
extern void func_8011CCD8(void *);
extern void func_8011C3C8(void *, void *);

void Boxing_DrawConfetti_80104434(void *mat, u32 *ot) {
    Tri t;
    s16 otz;
    Part *p;
    s16 i;
    PolyF3 *prim;
    Tri *tp;

    otz = 0;
    func_8011CD18(0x800);
    func_8011CCF8(0xA0, 0x80);
    func_8011CCA8(mat);
    func_8011CCD8(mat);
    p = D_80146100_confetti;
    i = 0;
    tp = &D_80147470_confettiShapes[p->w & 0x1F];
    t.v[0] = tp->v[0];
    t.v[1] = tp->v[1];
    t.v[2] = tp->v[2];
    t.v[0].vx += p->x;
    t.v[0].vy += p->y;
    t.v[0].vz += p->z;
    t.v[1].vx += p->x;
    t.v[1].vy += p->y;
    t.v[1].vz += p->z;
    t.v[2].vx += p->x;
    t.v[2].vy += p->y;
    t.v[2].vz += p->z;
    do {
        gte_ldv3(&t.v[0], &t.v[1], &t.v[2]);
        gte_rtpt();
        p->x = ((p->x + 0x202 + (i & 1)) & 0x3FF) - 0x200;
        p->y = (p->y + 2) | 0xFE00;
        p->w = p->w + 1;
        p->z = ((p->z + 0x201 + (i & 1)) & 0x3FF) - 0x200;
        p++;
        tp = &D_80147470_confettiShapes[p->w & 0x1F];
    t.v[0] = tp->v[0];
    t.v[1] = tp->v[1];
    t.v[2] = tp->v[2];
        t.v[0].vx += p->x;
        t.v[0].vy += p->y;
        t.v[0].vz += p->z;
        t.v[1].vx += p->x;
        t.v[1].vy += p->y;
        t.v[1].vz += p->z;
        t.v[2].vx += p->x;
        t.v[2].vy += p->y;
        t.v[2].vz += p->z;
        gte_stszotz_b800(&otz);
        prim = (PolyF3 *)D_800BCE24_primCursor;
        prim->c0 = D_8012CC50_confettiColors[i & 7];
        prim->tag = 0x4000000;
        gte_stsxy3(&prim->xy0, &prim->xy1, &prim->xy2);
        if ((u16)otz < 0x400) {
            func_8011C3C8(ot - otz, D_800BCE24_primCursor);
            D_800BCE24_primCursor += sizeof(PolyF3);
        }
        i++;
    } while (i < 0x50);
}
