#include "ctx.h"
#include "collision.h"
extern CollisionNode D_800BBE60_collisionNodes[];
s32 Collision_GetType_80072214(s32 id) {
    CollisionNode *base = D_800BBE60_collisionNodes;
    CollisionNode *p = &base[(s16)id];
    if (p->owner != 0) id = p->owner->collNode;
    else id = (s16)id;
    if ((u32)id > 0x100) return -2;
    return D_800BBE60_collisionNodes[id].type;
}
