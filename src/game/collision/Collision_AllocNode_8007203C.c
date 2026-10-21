#include "ctx.h"
#include "collision.h"

extern CollisionNode D_800BBE60_collisionNodes[256];

CollisionNode *Collision_AllocNode_8007203C(void) {
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (D_800BBE60_collisionNodes[i].type < 0) {
            D_800BBE60_collisionNodes[i].id = i;
            return &D_800BBE60_collisionNodes[i];
        }
    }

    return (CollisionNode *)0;
}
