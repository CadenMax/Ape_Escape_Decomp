#include "ctx.h"
#include "zako.h"
#include "collision.h"

extern CollisionShape *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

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
