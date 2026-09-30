#include "ctx.h"

typedef struct UnkB {
    u8 pad0[0x20];
    MATRIX unk20;
    MATRIX unk40;
    MATRIX unk60;
} UnkB;

extern void func_80030200(void *, SVECTOR *);

void Matrix_FromDirUp_80014AA4(s32 *arg0, s32 *arg1, MATRIX *m, s32 mode) {
    SVECTOR c;
    SVECTOR b;
    SVECTOR a;

    func_80030200(arg0, &a);
    func_80030200(arg1, &b);
    a.vx = -a.vx;
    a.vy = -a.vy;
    a.vz = -a.vz;
    c.vx = ((b.vy * a.vz) - (b.vz * a.vy)) / 4096;
    c.vy = ((b.vz * a.vx) - (b.vx * a.vz)) / 4096;
    c.vz = ((b.vx * a.vy) - (b.vy * a.vx)) / 4096;
    func_80030200(&c, &c);
    switch (mode) {
    case 0:
        a.vx = ((c.vy * b.vz) - (c.vz * b.vy)) / 4096;
        a.vy = ((c.vz * b.vx) - (c.vx * b.vz)) / 4096;
        a.vz = ((c.vx * b.vy) - (c.vy * b.vx)) / 4096;
        break;
    case 1:
        b.vx = ((a.vy * c.vz) - (a.vz * c.vy)) / 4096;
        b.vy = ((a.vz * c.vx) - (a.vx * c.vz)) / 4096;
        b.vz = ((a.vx * c.vy) - (a.vy * c.vx)) / 4096;
        break;
    }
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
