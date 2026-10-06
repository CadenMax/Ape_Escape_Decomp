#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x, y, z;
    s16 unk6, bone, vertex;             // vertex index for Zako_GetBonePoint_80051640 (D_8013FC68_bonePoint2 = D_8013FC50_bonePoints[2])
} Unk12;

typedef struct {
    u8 pad0[0x54];
} Unk84;

extern Unk12 D_8013FC68_bonePoint2[];
extern Unk84 D_8013F998_emitterRings[];

extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, Unk84 *, s32, s32, SVECTOR *);

void ZakoAI_Type6C_Emitters_8013E2B0(Zako *z, s32 idx) {
    SVECTOR axis;
    SVECTOR pos;
    Unk84 *ring;
    Unk12 *a;
    Unk12 *b;
    Unk12 *c;
    s32 dx, dz;

    if (((z->flags.w >> 2) & 1) == 0) {
        a = &D_8013FC68_bonePoint2[0];
        b = &D_8013FC68_bonePoint2[1];
        c = &D_8013FC68_bonePoint2[2];
        axis.vx = c->x - b->x;
        axis.vy = c->y - b->y;
        axis.vz = c->z - b->z;
        VectorNormalSS(&axis, &axis);

        ring = &D_8013F998_emitterRings[idx];
        dx = -((z->dir.vz * 75) >> 11);
        dz = (z->dir.vx * 75) >> 11;
        pos.vx = (a->x + b->x) / 2 + dx;
        pos.vy = (a->y + b->y) / 2;
        pos.vz = (a->z + b->z) / 2 + dz;
        Effect_SpawnRings_800702E4(&pos, ring, 1, 0, &axis);
        pos.vx = (a->x + b->x) / 2 - dx;
        pos.vz = (a->z + b->z) / 2 - dz;
        Effect_SpawnRings_800702E4(&pos, ring, 1, 0, &axis);
    }
}
