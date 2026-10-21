#include "ctx.h"

typedef struct Vec8 {
    s16 vx;                             // SVECTOR.vx
    s16 vy;                             // SVECTOR.vy
    s16 vz;                             // SVECTOR.vz
    s16 pad;                            // SVECTOR.pad
} Vec8;

extern void *VectorNormalSS(void *, void *);

void Matrix_FromDir_8001486C(Vec8 *dir, MATRIX *m) {
    SVECTOR c;
    SVECTOR b;
    SVECTOR a;

    VectorNormalSS(dir, &a);
    a.vx = -a.vx;
    a.vy = -a.vy;
    a.vz = -a.vz;
    if (a.vx == 0 && a.vz == 0) {
        b.vy = 0;
        b.vx = 0;
        b.vz = 0x1000;
    } else {
        b.vz = 0;
        b.vx = 0;
        b.vy = 0x1000;
    }

    c.vx = ((b.vy * a.vz) - (b.vz * a.vy)) / 4096;
    c.vy = ((b.vz * a.vx) - (b.vx * a.vz)) / 4096;
    c.vz = ((b.vx * a.vy) - (b.vy * a.vx)) / 4096;
    VectorNormalSS(&c, &c);
    b.vx = ((a.vy * c.vz) - (a.vz * c.vy)) / 4096;
    b.vy = ((a.vz * c.vx) - (a.vx * c.vz)) / 4096;
    b.vz = ((a.vx * c.vy) - (a.vy * c.vx)) / 4096;
    m->m[0][0] = c.vx;
    m->m[1][0] = c.vy;
    m->m[2][0] = c.vz;
    m->m[0][1] = b.vx;
    m->m[1][1] = b.vy;
    m->m[2][1] = b.vz;
    m->m[0][2] = a.vx;
    m->m[1][2] = a.vy;
    m->m[2][2] = a.vz;
}
