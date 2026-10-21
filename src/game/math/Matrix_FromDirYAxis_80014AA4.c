#include "ctx.h"

typedef struct UnkB {
    u8 pad0[0x20];
    MATRIX unk20;
    MATRIX unk40;
    MATRIX unk60;
} UnkB;

extern void VectorNormalSS(void *, SVECTOR *);

// Builds a rotation matrix from a facing direction (Z column, negated) and a Y-axis vector (Y column); mode
// 0 re-derives the facing, mode 1 the Y axis, to keep them perpendicular. Was Matrix_FromDirUp: the Y axis
// points world-DOWN at rest (y grows down) - in game, holding Spike's at (0,-0x1000,0) draws him upside down.
void Matrix_FromDirYAxis_80014AA4(s32 *dir, s32 *up, MATRIX *m, s32 mode) {
    SVECTOR c;
    SVECTOR b;
    SVECTOR a;

    VectorNormalSS(dir, &a);
    VectorNormalSS(up, &b);
    a.vx = -a.vx;
    a.vy = -a.vy;
    a.vz = -a.vz;
    c.vx = ((b.vy * a.vz) - (b.vz * a.vy)) / 4096;
    c.vy = ((b.vz * a.vx) - (b.vx * a.vz)) / 4096;
    c.vz = ((b.vx * a.vy) - (b.vy * a.vx)) / 4096;
    VectorNormalSS(&c, &c);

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
