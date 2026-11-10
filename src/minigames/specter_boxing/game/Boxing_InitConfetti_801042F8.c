// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_Rand_80111D38
#define DECLARES_ApplyMatrixSV
#include "ctx.h"
#include "boxing.h"
#include "libgte.h"

// Declared as returning u16 (the definition returns s16): the shipped code in this file needs it.
u16 Boxing_Rand_80111D38(void);

// Declared as returning void and taking v0 as s16 * (Sony's declaration in libgte.h: SVECTOR *ApplyMatrixSV(MATRIX *m,
// SVECTOR *v0, SVECTOR *v1)): the shipped code in this file needs it.
extern void ApplyMatrixSV(MATRIX *, s16 *, SVECTOR *);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_8012CC70_confettiTriangle[] = { 0, 0, 12, 0, -9, 0, -6, 0, 9, 0, -6, 0 };

// Data other files use too (declared in their headers), defined in the file that owns it.
BoxingConfetti D_80146100_confetti[0x50];
BoxingConfettiShape D_80147470_confettiShapes[0x20];

void Boxing_InitConfetti_801042F8(void) {
    s16 i;
    s16 j;
    MATRIX m;
    SVECTOR v;
    BoxingConfetti *p;
    SVECTOR *sv;

    p = D_80146100_confetti;

    for (i = 0; i < 0x50; i++) {
        p->x = (Boxing_Rand_80111D38() & 0x3FF) - 0x200;
        p->y = Boxing_Rand_80111D38() | 0xFE00;
        p->z = (Boxing_Rand_80111D38() & 0x3FF) - 0x200;
        p->spin = Boxing_Rand_80111D38() & 0xFF;
        p++;
    }

    sv = D_80147470_confettiShapes[0].v;

    for (i = 0; i < 0x20; i++) {
        v.vx = i * 0x80;
        v.vy = -v.vx;
        v.vz = v.vx / 2;
        RotMatrix(&v, &m);

        for (j = 0; j < 3; j++) {
            ApplyMatrixSV(&m, &D_8012CC70_confettiTriangle[j * 4], sv++);
        }
    }
}
