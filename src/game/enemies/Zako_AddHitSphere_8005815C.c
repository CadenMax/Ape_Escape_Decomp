#include "ctx.h"
#include "zako.h"
#include "collision.h"

extern CollisionShape *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

// Registers a hit sphere (height 0) for the zako as a type-6 collision node, facing along the zako's dir
// (Zako_ApplyKnockback_8005242C hands a hitter shape's dir to Matrix_FromDirXZ_80014824 via Zako_StartKnockback).
// Callers pass attack 0, 1, 0x201, 0x800, 0x801 or 0xB00 (Collision_UpdateAttack_800780E8 shifts a type-6 shape's
// attack << 12 into the hit body's contact word) and collFlags 0x100, 0x101 or 0x200-0x204.
CollisionShape *Zako_AddHitSphere_8005815C(Zako *z, s16 radius, s16 px, s16 py, s16 pz, s16 attack, s16 collFlags) {
    CollisionShape *shape;

    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->dir = z->dir;
        shape->x = px;
        shape->y = py;
        shape->z = pz;
        shape->radius = radius;
        shape->height = 0;
        shape->attack = attack;
        shape->flags = collFlags;
        Collision_Set_80071EA4(6, shape, z);
    }

    return shape;
}
