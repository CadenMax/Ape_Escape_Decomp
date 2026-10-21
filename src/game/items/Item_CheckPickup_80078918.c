#include "ctx.h"
#include "collision.h"

extern CollisionNode *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void Collision_GetCenter_80077C88(s16 arg0, CollisionShape *arg1, s16 *arg2);
extern void Item_Collect_80078A78(s16 arg0);

s32 Item_CheckPickup_80078918(s32 arg0, CollisionNode *item) {
    CollisionNode *node;
    CollisionShape *obj;
    s16 *pos;
    s16 type;
    s16 t8;
    s16 t13;

    pos = (s16 *)0x1F8000F0;
    t8 = 8;
    t13 = 13;

    if (item->shape->contact != 0) {
        return 0;
    }

    node = D_800B21B8_collisionHead;
    if (node != 0) {
        do {
            type = node->type;
            if (type == 1 || type == 2 || type == t8 || type == t13) {
                obj = node->shape;
                Collision_GetCenter_80077C88(node->type, obj, pos);

                if (Vec_Length_80046638(pos[0] - item->shape->x, pos[1] - item->shape->y, pos[2] - item->shape->z) < obj->radius + item->shape->radius) {
                    Item_Collect_80078A78(item->shape->attack);
                    item->shape->contact = (node->type << 28) | (node->id & 0xFFF);
                    return 0;
                }
            }

            node = node->next;
        } while (node != 0);
    }

    return 0;
}
