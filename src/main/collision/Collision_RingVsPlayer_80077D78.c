#include "ctx.h"
#include "collision.h"
#define ABS(x) (((x) < 0) ? -(x) : (x))

extern CollisionNode *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Collision_GetCenter_80077C88(s16, CollisionShape *, s16 *);
extern s32 func_80098400(void);

static inline u32 mk(u32 a, u32 b) { return a | b; }
s32 Collision_RingVsPlayer_80077D78(s32 ownerType, CollisionNode *ring) {
    CollisionNode *node;
    CollisionShape *obj;
    s16 *pos;
    s32 dist;
    s32 k;

    pos = (s16 *)0x1F8000F0;
    for (node = D_800B21B8_collisionHead; node != 0; ) {
        if (node->type != 1) {
            node = node->next;
            continue;
        }
        if (node->shape->contact == 0) goto ok;
        if (((u32)node->shape->contact >> 28) == 10) goto ok;
        node = node->next;
        continue;
ok:
        obj = node->shape;
        Collision_GetCenter_80077C88(node->type, obj, pos);
        dist = Vec_Length_80046638(pos[0] - ring->shape->x, 0, (s16)(u16)pos[2] - ring->shape->z);
        if (ABS(dist - ring->shape->radius) < ring->shape->height) {
        if (obj->y - obj->height - 0x40 < ring->shape->y && ring->shape->y < obj->y + 0x40) {
            k = ring->shape->unk24;
            k <<= 12;
            if (func_80098400() == 0) {
                node->shape->contact = mk(k & 0xFFFF000, ((u16)ring->id & 0xFFF) | 0xB0000000);
                ring->shape->contact = 0x60000000;
                if (ring->owner != 0) {
                    ring->owner->contact = 0x60000000;
                }
            } else {
                ring->shape->contact = mk(k & 0xFFFF000, ((u16)node->id & 0xFFF) | 0xB0000000);
            }
        }
        }
        node = node->next;
    }
    return 0;
}
