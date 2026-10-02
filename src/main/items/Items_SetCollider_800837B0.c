#include "ctx.h"

typedef struct S2 {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    u8 pad[0x14];
    s16 radius;                         // CollisionShape.radius
    u8 pad2[2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} S2;

typedef struct S1 {
    S2 *obj;                            // obj
    s16 x;                              // x
    s16 y;                              // y
    s16 z;                              // z
    u8 type;                            // type
} S1;

void Items_SetCollider_800837B0(S1 *item) {
    item->obj->x = item->x;
    item->obj->y = item->y;
    item->obj->z = item->z;
    item->obj->unk24 = item->type;
    item->obj->flags = 0;
    item->obj->radius = 0x80;
}
