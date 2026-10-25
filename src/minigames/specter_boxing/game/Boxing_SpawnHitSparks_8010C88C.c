#include "ctx.h"

typedef struct Tex16 {
    u8 pad0[0x10];
} Tex16;

typedef struct Part {
    s16 x;                              // position x (px >> 8)
    s16 y;                              // position y
    s16 z;                              // position z
    s16 pad6;
    s16 vx;                             // velocity x, added to px each frame
    s16 vy;                             // velocity y
    s16 vz;                             // velocity z
    s16 padE;
    s32 px;                             // x << 8 (sub-unit position)
    s32 py;                             // y << 8
    s32 pz;                             // z << 8
    s32 pad1C;
    u8 type;                            // particle type: indexes D_8012CEC4_particleLife and D_8012CED4_particleTex; type 3 grows instead of shrinking
    u8 life;                            // frames left, from D_8012CEC4_particleLife[type]; 0 = free slot; brightness = life * 16 + 0x20, capped at 0x80
    u8 size;                            // base size (spawn arg); drawn size = (scale * size >> 4 << 11) / (screen z / 4), capped at 0x60
    u8 scale;                           // size multiplier: life + 1, or 4 - life for type 3
    Tex16 *tex;                         // D_80135EA0_textures entry for the type
} Part;

extern Part D_80168970_particles[];
extern s16 D_8012CEC4_particleLife[];
extern s16 D_8012CED4_particleTex[];
extern Tex16 D_80135EA0_textures[];
extern s16 D_8012E354_sinTable[];
extern s32 D_8012CEE4_sparkSpreadMatrixA[];
extern s32 D_8012CF04_sparkSpreadMatrixB[];
extern s16 Boxing_Rand_80111D38(void);
extern void ApplyMatrixSV(void *, SVECTOR *, void *);

static inline Part *alloc_part(s16 x, s16 y, s16 z, s16 type, u16 size) {
    Part *p;
    Tex16 *tex;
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
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = 0;
    p->vy = 0;
    p->vz = 0;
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
    Part *p;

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

    *(SVECTOR *)&p->vx = v;

    if (n < 0x20) {
        return;
    }

    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }

    ApplyMatrixSV(D_8012CEE4_sparkSpreadMatrixA, &v, &p->vx);

    if (n < 0x60) {
        return;
    }

    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }

    ApplyMatrixSV(D_8012CF04_sparkSpreadMatrixB, &v, &p->vx);
}
