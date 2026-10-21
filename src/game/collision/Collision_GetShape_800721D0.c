#include "ctx.h"
#include "collision.h"

extern CollisionNode D_800BBE60_collisionNodes[];

CollisionShape *Collision_GetShape_800721D0(s16 id) {
    CollisionShape *ret;

    if ((u16)id <= 0x100) {
        ret = D_800BBE60_collisionNodes[id].shape;
    } else {
        ret = 0;
    }

    return ret;
}
