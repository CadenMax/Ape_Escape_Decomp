#include "ctx.h"
#include "collision.h"

typedef struct Struct800B21B0 {
    s16 handle;                         // SE 0x16 loop handle from Sound_PlayLooped_800879B8
    s16 playing;                        // 1 while the SE 0x16 loop runs
} Struct800B21B0;

extern CollisionNode D_800BBE60_collisionNodes[256];
extern Struct800B21B0 D_800B21B0_rcCarEngineSe;
extern CollisionNode *D_800B21B8_collisionHead;
extern CollisionNode *D_800B21BC_collisionTail;
extern s16 D_800F5B38_rcCarFloorObj;

extern void Sound_StopSE_80088144(s32, s16);

s32 Collision_Remove_80072078(CollisionShape *shape) {
    CollisionNode *found;
    CollisionNode *next;
    s32 i;

    found = 0;

    for (i = 0; i < 0x100; i++) {
        if (D_800BBE60_collisionNodes[i].shape == shape) {
            found = &D_800BBE60_collisionNodes[i];
            break;
        }
    }

    if (found == 0) {
        return -1;
    }

    if (found->type == 2) {
        D_800F5B38_rcCarFloorObj = -1;

        if (D_800B21B0_rcCarEngineSe.playing != 0) {
            Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.handle);
            D_800B21B0_rcCarEngineSe.playing = 0;
        }
    }

    found->type = -1;
    found->id = -1;
    found->owner = 0;
    found->shape = 0;

    if (D_800B21B8_collisionHead == found) {
        next = found->next;
        if (next == 0) {
            D_800B21B8_collisionHead = 0;
            D_800B21BC_collisionTail = 0;
        } else {
            D_800B21B8_collisionHead = next;
            found->next->prev = 0;
        }
    } else {
        if (D_800B21BC_collisionTail == found) {
            D_800B21BC_collisionTail = found->prev;
        }

        next = found->next;
        if (next == 0) {
            found->prev->next = 0;
        } else {
            found->prev->next = next;
            found->next->prev = found->prev;
        }
    }

    found->next = 0;
    found->prev = 0;
    return 0;
}
