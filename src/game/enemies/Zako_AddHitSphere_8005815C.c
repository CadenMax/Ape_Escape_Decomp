#include "ctx.h"
#include "zako.h"

typedef struct Unk8005815CSub {
    s32 x;                              // shape position (px)
    s32 y;                              // (py)
    s32 z;                              // (pz)
    s32 unkC;
    s32 unk10;
    s32 unk14;
    SVECTOR dir;                        // copy of the zako's dir (SVECTOR); Zako_ApplyKnockback_8005242C hands a hitter shape's +0x18 to Matrix_FromDirXZ_80014824 via Zako_StartKnockback
    s16 radius;                         // sphere radius
    s16 height;                         // 0 for a sphere
    s16 unk24;                          // CollisionShape.attack (the parameter attack; values passed include 0, 1, 0x201, 0x800, 0x801, 0xB00); Collision_UpdateAttack_800780E8 shifts a type-6 shape's +0x24 << 12 into the hit body's contact word
    s16 flags;                          // CollisionShape.flags (the parameter collFlags; values passed include 0x100, 0x101, 0x200-0x204)
} Unk8005815CSub;

extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

Unk8005815CSub *Zako_AddHitSphere_8005815C(Zako *z, s16 radius, s16 px, s16 py, s16 pz, s16 attack, s16 collFlags) {
    Unk8005815CSub *shape;

    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->dir = z->dir;
        shape->x = px;
        shape->y = py;
        shape->z = pz;
        shape->radius = radius;
        shape->height = 0;
        shape->unk24 = attack;
        shape->flags = collFlags;
        Collision_Set_80071EA4(6, shape, z);
    }

    return shape;
}
