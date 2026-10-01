#include "ctx.h"
#include "collision.h"

typedef struct Unk800B21B0 {
    s16 handle;                         // SE 0x16 loop handle from Sound_PlayLooped_800879B8
    s16 playing;                        // 1 while the SE 0x16 loop runs
} Unk800B21B0;

extern CollisionNode *Collision_AllocNode_8007203C(void);
extern s32 func_800A3800(char *, s32);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern char D_800A5E00_strCollisionSetError[];
extern Unk800B21B0 D_800B21B0_rcCarEngineSe;
extern CollisionNode *D_800B21B8_collisionHead;
extern CollisionNode *D_800B21BC_collisionTail;

// Registers a collision node {type, shape, owner} in the active list (head
// D_800B21B8_collisionHead, tail D_800B21BC_collisionTail). Out of nodes prints the developers' "Collision_set
// Error %d". 55 callers.
s32 Collision_Set_80071EA4(s32 bodyType, CollisionShape *shape, CollisionOwner *owner) {
    CollisionNode *node;
    CollisionNode *last;
    u16 type;

    node = Collision_AllocNode_8007203C();
    if (node == 0) {
        func_800A3800(D_800A5E00_strCollisionSetError, bodyType);
        return -1;
    }

    node->type = bodyType;
    node->owner = owner;
    node->shape = shape;

    if ((node->type == 1) || (node->type == 3) || (node->type == 4) || (node->type == 5)) {
        if (owner != 0) {
            node->owner->collNode = node->id;
        }
    }

    if (node->type == 3) {
        node->shape->flags |= 0x8000;
    }

    if (node->type == 2) {
        if (owner != 0) {
            node->owner->collNode = node->id;
        }
        D_800B21B0_rcCarEngineSe.handle = Sound_PlayLooped_800879B8(1, 0x16);
        D_800B21B0_rcCarEngineSe.playing = 1;
    }

    node->shape->life = 0;
    type = node->type;
    if (((u32) (type - 6) < 3U) || ((u32) (type - 0xC) < 6U)) {
        node->shape->life = 1;
    }

    if (D_800B21B8_collisionHead == 0) {
        D_800B21B8_collisionHead = node;
        D_800B21BC_collisionTail = node;
        node->next = 0;
        node->prev = 0;
    } else {
        last = D_800B21BC_collisionTail;
        D_800B21BC_collisionTail = node;
        last->next = node;
        node->next = 0;
        node->prev = last;
    }
    return 0;
}
