#include "ctx.h"
#include "collision.h"

extern CollisionNode *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 Collision_GetCenter_80077C88(s16 type, CollisionShape *src, s16 *dst);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline u32 mk(u32 a, u32 b) { return a | b; }

s32 Collision_SphereVsBodies_80077F48(s32 ownerType, CollisionNode *body) {
    CollisionNode *node;
    CollisionShape *obj;
    s16 *pos;
    s32 r;

    pos = (s16 *)0x1F8000F0;
    node = D_800B21B8_collisionHead;
    if (node != 0) do {
        if ((u16)(node->type - 3) >= 3) {
            node = node->next;
            continue;
        }

        // goto ok: entering the body only by jumps makes it re-read node->shape and
        // node->type there; an || test reuses them. Needed for the byte match
        if (node->shape->contact == 0) goto ok;

        if (((u32)node->shape->contact >> 28) == 10) goto ok;
        node = node->next;
        continue;
ok:
        obj = node->shape;
        Collision_GetCenter_80077C88(node->type, obj, pos);

        if (Vec_Length_80046638(pos[0] - body->shape->x, 0, pos[2] - body->shape->z) < obj->radius + body->shape->radius) {
            r = body->shape->radius + abs(obj->height / 2);
            if (ABS(pos[1] - body->shape->y) < r) {
                node->shape->contact = mk((body->shape->attack << 12) & 0xFFFF000, (body->id & 0xFFF) | 0xB0000000);
                body->shape->contact = 0x60000000;
            }
        }

        node = node->next;
    } while (node != 0);

    return 0;
}
