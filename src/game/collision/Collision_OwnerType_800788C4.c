#include "ctx.h"
#include "collision.h"

extern CollisionNode *D_800B21B8_collisionHead;

s16 Collision_OwnerType_800788C4(CollisionOwner *obj) {
    CollisionNode *node;
    CollisionNode *next;

    if (obj == 0) {
        return -1;
    }

    node = D_800B21B8_collisionHead;
    while (node != 0) {
        next = node->next;

        if (obj->collNode == node->id) {
            return node->type;
        }

        node = next;
    }

    return -1;
}
