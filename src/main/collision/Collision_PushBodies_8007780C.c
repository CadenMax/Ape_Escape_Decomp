#include "ctx.h"
#include "collision.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

extern CollisionNode *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Collision_GetCenter_80077C88(s16, CollisionShape *, u16 *);
extern void VectorNormalS(s32 *, s16 *);
extern void Camera_MoveCurrent_800476B0(s32, s32, s32);

s32 Collision_PushBodies_8007780C(CollisionNode *self) {
    CollisionNode *node;
    CollisionShape *obj;
    s32 *d;
    s16 *out;
    u16 *pa;
    u16 *pb;
    s16 sx;
    s16 sz;
    s16 x;
    s16 z;

    d = (s32 *)0x1F8000F0;
    out = (s16 *)0x1F800100;
    pa = (u16 *)0x1F800108;
    pb = (u16 *)0x1F800110;
    if (self->shape->contact != 0) {
        return 0;
    }
    for (node = D_800B21B8_collisionHead; node != 0;) {
        if (self == node) {
            node = node->next;
            continue;
        }
        if (node->type <= 0) {
            node = node->next;
            continue;
        }
        if (node->type >= 6) {
            goto adv;
        }
        if (node->shape->contact != 0) {
            goto adv;
        }
        if (self->type == 3 && node->type != 1 && node->type != 3 && node->type != 2) {
            goto adv;
        }
        if (self->type == 4) {
            if (node->type == 3) {
                goto adv;
            }
            if (node->type == 4) {
                goto adv;
            }
        }
        if (self->type == 5) {
            if (node->type == 5) {
                goto adv;
            }
            if (node->type == 3) {
                goto adv;
            }
        }
        obj = node->shape;
        Collision_GetCenter_80077C88(node->type, obj, pb);
        for (;;) {
            Collision_GetCenter_80077C88(self->type, self->shape, pa);
            d[0] = (s16)pb[0] - (s16)pa[0];
            d[1] = (s16)pb[1] - (s16)pa[1];
            d[2] = (s16)pb[2] - (s16)pa[2];
            if (Vec_Length_80046638(d[0], 0, d[2]) < obj->radius + self->shape->radius) {
                s32 lim = abs(self->shape->height / 2) + abs(obj->height / 2);

                if ((s16)pb[1] - (s16)pa[1] >= 0) {
                    if ((s16)pb[1] - (s16)pa[1] >= lim) {
                        break;
                    }
                } else if ((s16)pa[1] - (s16)pb[1] < lim) {
                } else {
                    break;
                }
                {
                    if ((node->type == 5 && self->type == 4) || (node->type == 4 && self->type == 5) || node->type == 1) {
                        node->shape->contact = (self->type << 28) | self->id;
                    }
                    self->shape->contact = (node->type << 28) | node->id;
                    if (self->type != 3 || node->type != self->type) {
                        VectorNormalS(d, out);
                        sx = out[0] >> 10;
                        sz = out[2] >> 10;
                        x = sx;
                        z = sz;
                        if ((u16)(sx + 3) < 7 && (u16)(sz + 3) < 7) {
                            x = (x < 0) ? -4 : 4;
                            z = (z < 0) ? -4 : 4;
                        }
                        if ((((s16)self->shape->flags & 0x8000) && (u16)(node->type - 1) < 2) || (self->type == 5 && node->type == 4)) {
                            node->shape->x += x;
                            node->shape->z += z;
                            Collision_GetCenter_80077C88(node->type, node->shape, pb);
                            if (node->type == 1) {
                                Camera_MoveCurrent_800476B0(x, 0, z);
                            }
                        } else {
                            self->shape->x -= x;
                            self->shape->z -= z;
                        }
                        continue;
                    }
                }
            }
            break;
        }
    adv:
        node = node->next;
    }
    return 0;
}
