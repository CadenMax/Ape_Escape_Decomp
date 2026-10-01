#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Star;

extern Star D_80146100_confetti[];
extern Star D_80147470_confettiShapes[];
extern s16 D_8012CC70_confettiTriangle[];
extern u16 Boxing_Rand_80111D38(void);
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void func_8011CB08(MATRIX *, s16 *, Star *);

void Boxing_InitConfetti_801042F8(void) {
    s16 i;
    s16 j;
    MATRIX m;
    SVECTOR v;
    Star *p;

    p = D_80146100_confetti;
    for (i = 0; i < 0x50; i++) {
        p->a = (Boxing_Rand_80111D38() & 0x3FF) - 0x200;
        p->b = Boxing_Rand_80111D38() | 0xFE00;
        p->c = (Boxing_Rand_80111D38() & 0x3FF) - 0x200;
        p->d = Boxing_Rand_80111D38() & 0xFF;
        p++;
    }
    p = D_80147470_confettiShapes;
    for (i = 0; i < 0x20; i++) {
        v.vx = i * 0x80;
        v.vy = -v.vx;
        v.vz = v.vx / 2;
        func_8011CF98(&v, &m);
        for (j = 0; j < 3; j++) {
            func_8011CB08(&m, &D_8012CC70_confettiTriangle[j * 4], p++);
        }
    }
}
