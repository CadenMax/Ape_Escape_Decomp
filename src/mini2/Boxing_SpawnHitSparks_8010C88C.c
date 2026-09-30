#include "ctx.h"

typedef struct Tex16 {
    u8 pad0[0x10];
} Tex16;

typedef struct Part {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    Tex16 *unk24;
} Part;

extern Part D_80168970_particles[];
extern s16 D_8012CEC4_particleLife[];
extern s16 D_8012CED4_particleTex[];
extern Tex16 D_80135EA0_textures[];
extern s16 D_8012E354_sinTable[];
extern s32 D_8012CEE4_sparkSpreadMatrixA[];
extern s32 D_8012CF04_sparkSpreadMatrixB[];
extern s32 Boxing_Rand_80111D38(void);
extern void func_8011CB08(void *, SVECTOR *, void *);

static inline Part *alloc_part(s16 x, s16 y, s16 z, s16 type, u16 arg4) {
    Part *p;
    Tex16 *tex;
    u8 c;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; i++, p++) {
        if (p->unk21 == 0) {
            break;
        }
    }
    if (i >= 8) {
        return 0;
    }
    p->unk10 = x << 8;
    p->unk14 = y << 8;
    p->unk18 = z << 8;
    p->unk0 = x;
    p->unk2 = y;
    p->unk4 = z;
    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk20 = type;
    tex = &D_80135EA0_textures[D_8012CED4_particleTex[type]];
    p->unk23 = 0;
    p->unk24 = tex;
    c = D_8012CEC4_particleLife[type];
    p->unk22 = arg4;
    p->unk21 = c;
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
    *(SVECTOR *)&p->unk8 = v;
    if (n < 0x20) {
        return;
    }
    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }
    func_8011CB08(D_8012CEE4_sparkSpreadMatrixA, &v, &p->unk8);
    if (n < 0x60) {
        return;
    }
    p = alloc_part(x, y, z, 4, s);
    if (p == 0) {
        return;
    }
    func_8011CB08(D_8012CF04_sparkSpreadMatrixB, &v, &p->unk8);
}
