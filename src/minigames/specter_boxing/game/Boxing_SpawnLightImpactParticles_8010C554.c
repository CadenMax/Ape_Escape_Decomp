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

// Data other files use too (declared in their headers), defined in the file that owns it.
// Per particle type; each table runs to the next (8 entries), and the code reads at least entry 5.
s16 D_8012CEC4_particleLife[8] = { 6, 6, 6, 3, 10, 6, 6, 6 };
s16 D_8012CED4_particleTex[8] = { 0, 0, 0, 0, 4, 5, 4, 4 };
s32 D_8012CEE4_sparkSpreadMatrixA[] = { 167772160, -167709184, 167772160, -167769600, 0, 0, 0, 0 };
s32 D_8012CF04_sparkSpreadMatrixB[] = { -67108864, -218041600, -67108864, -218039296, 0, 0, 0, 0 };

void Boxing_SpawnLightImpactParticles_8010C554(s16 x, s16 y, s16 z, SVECTOR *unused) {
    SVECTOR v;
    s16 r;
    BoxingParticle *p;

    r = Boxing_Rand_80111D38();
    v.vx = D_8012E354_sinTable[r & 0x3FF] * 3;
    v.vy = D_8012E354_sinTable[(r + 0x100) & 0x3FF] * 3;
    v.vz = 0;
    p = alloc_part(x, y, z, 5, 0x10);
    if (p == 0) {
        return;
    }

    *(SVECTOR *)&p->vel.vx = v;
    p = alloc_part(x, y, z, 5, 0x10);
    if (p == 0) {
        return;
    }

    ApplyMatrixSV(D_8012CEE4_sparkSpreadMatrixA, &v, &p->vel.vx);
    p = alloc_part(x, y, z, 5, 0x10);
    if (p == 0) {
        return;
    }

    ApplyMatrixSV(D_8012CF04_sparkSpreadMatrixB, &v, &p->vel.vx);
}
