#include "ctx.h"
#include "boxing.h"

//  SZ3 read, biased by -0x800 and quartered, stored as a short -- local, in
// the style of inline_n.h's gte_stszotz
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
    u32 tag;
    u32 c0;
    u32 xy0;
    u32 xy1;
    u32 xy2;
} PolyF3;

extern BoxingConfetti D_80146100_confetti[];
extern BoxingConfettiShape D_80147470_confettiShapes[];
extern u32 D_8012CC50_confettiColors[];
extern u8 *D_80135D28_primCursor;

extern void SetGeomScreen(s32);
extern void SetGeomOffset(s32, s32);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern void AddPrim(void *, void *);

void Boxing_DrawConfetti_80104434(void *mat, u32 *ot) {
    BoxingConfettiShape t;
    s16 otz;
    BoxingConfetti *p;
    s16 i;
    PolyF3 *prim;
    BoxingConfettiShape *tp;

    otz = 0;
    SetGeomScreen(0x800);
    SetGeomOffset(0xA0, 0x80);
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    p = D_80146100_confetti;
    i = 0;
    tp = &D_80147470_confettiShapes[p->spin & 0x1F];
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
        p->spin = p->spin + 1;
        p->z = ((p->z + 0x201 + (i & 1)) & 0x3FF) - 0x200;
        p++;
        tp = &D_80147470_confettiShapes[p->spin & 0x1F];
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
        prim = (PolyF3 *)D_80135D28_primCursor;
        prim->c0 = D_8012CC50_confettiColors[i & 7];
        prim->tag = 0x4000000;
        gte_stsxy3(&prim->xy0, &prim->xy1, &prim->xy2);

        if ((u16)otz < 0x400) {
            AddPrim(ot - otz, D_80135D28_primCursor);
            D_80135D28_primCursor += sizeof(PolyF3);
        }

        i++;
    } while (i < 0x50);
}
