// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_ApplyMatrixSV
#include "ctx.h"
#include "boxing.h"

// Declared as returning void and taking m as void * and v1 as void * (Sony's declaration in libgte.h: SVECTOR
// *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1)): the shipped code in this file needs it.
extern void ApplyMatrixSV(void *, SVECTOR *, void *);

static inline BoxingParticle *alloc_part(s16 x, s16 y, s16 z, s16 type, u16 size) {
    BoxingParticle *p;
    Tex *tex;
    u8 c;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; i++, p++) {
        if (p->life == 0) {
            break;
        }
    }

    if (i >= 8) {
        return 0;
    }

    p->px = x << 8;
    p->py = y << 8;
    p->pz = z << 8;
    p->pos.vx = x;
    p->pos.vy = y;
    p->pos.vz = z;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = 0;
    p->type = type;
    tex = &D_80135EA0_textures[D_8012CED4_particleTex[type]];
    p->scale = 0;
    p->tex = tex;
    c = D_8012CEC4_particleLife[type];
    p->size = size;
    p->life = c;
    return p;
}

void Boxing_SpawnHitSparks_8010C88C(s16 x, s16 y, s16 z, s16 n, SVECTOR *dir) {
    SVECTOR v;
    s16 s;
    BoxingParticle *p;

    p = alloc_part(x, y, z, 0, n + 0x10);
    if (p == 0) {
        return;
    }

    s = n + 0x20;
    if (s > 0x80) {
        s = 0x80;
    }

    v.vx = (dir->vx * s) >> 1;
    v.vy = (dir->vy * s) >> 1;
    v.vz = (dir->vz * s) >> 1;
    s = (s >> 4) + 0xC;
    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }

    *(SVECTOR *)&p->vel.vx = v;

    if (n < 0x20) {
        return;
    }

    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }

    ApplyMatrixSV(D_8012CEE4_sparkSpreadMatrixA, &v, &p->vel.vx);

    if (n < 0x60) {
        return;
    }

    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }

    ApplyMatrixSV(D_8012CF04_sparkSpreadMatrixB, &v, &p->vel.vx);
}
