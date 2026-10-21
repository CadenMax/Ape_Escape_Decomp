#include "ctx.h"
#include "collision.h"
#include "player.h"
#include "game.h"
#include "rccar.h"

extern CollisionNode *D_800B21B8_collisionHead;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Game D_800EC410_game;
extern s16 D_800B21AC_collisionKind;

extern s32 Collision_OwnerType_800788C4(CollisionOwner *);
extern s32 Collision_GetCenter_80077C88(s16, CollisionShape *, s16 *);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Collision_ReturnZero_80098400(void);
extern s32 Collision_QuerySurface_80078CFC(s32, s32 *, s16 *);
extern s32 Collision_HitSurfaceSE_80078868(s16, s16);
extern void Sound_PlaySEAt_80087AF8(s32, SVECTOR *);

extern int abs(int);
static inline u32 mkB(s16 id) { return (id & 0xFFF) | 0xB0000000; }
static inline s16 canHit(CollisionOwner *owner, CollisionNode *node) {
    return owner == 0 || (owner->collNode != node->id && node->owner == 0) ||
           (owner != node->owner && node->owner != 0);
}

s32 Collision_UpdateAttack_800780E8(s32 type, CollisionNode *self) {
    SVECTOR sv;
    s16 hit;
    VECTOR *d;
    s16 *pos;
    s32 *q;
    CollisionOwner *owner;
    s32 kind;
    CollisionNode *node;
    CollisionShape *obj;
    u32 f;
    s32 dist;
    s16 h;
    s32 lim;
    s32 dy;
    s32 sh;
    s32 mode;
    s32 r;
    s32 k;
    s16 x;
    s32 nv;

    d = (VECTOR *)0x1F8000F0;
    pos = (s16 *)0x1F800100;
    q = (s32 *)0x1F800108;

    if (self->shape->contact != 0) {
        return 0;
    }

    owner = self->owner;
    kind = Collision_OwnerType_800788C4(owner);
    node = D_800B21B8_collisionHead;
    if (node != 0) {
        do {
            if (self == node) continue;

            if (node->type <= 0) continue;

            if (node->type >= 6) continue;
            f = node->shape->contact;
            if (f != 0 && (f >> 28) >= 6 && (f >> 28) != 10) continue;

            if (node->type == 1 && owner != 0 && (owner->contact >> 28) == 8) continue;

            if (node->owner == (CollisionOwner *)&D_800EC2A0_player && owner == (CollisionOwner *)&D_800F5AE0_rcCar) continue;

            if (node->type == 3 && owner != (CollisionOwner *)&D_800EC2A0_player && owner != (CollisionOwner *)&D_800F5AE0_rcCar) continue;

            if (node->type == 4 && kind != 5 && owner != (CollisionOwner *)&D_800EC2A0_player && owner != (CollisionOwner *)&D_800F5AE0_rcCar) continue;

            if (!canHit(owner, node)) continue;
            obj = node->shape;
            Collision_GetCenter_80077C88(node->type, obj, pos);
            d->vx = pos[0] - self->shape->x;
            d->vy = pos[1] - self->shape->y;
            d->vz = pos[2] - self->shape->z;

            if (node->type == 6 || node->type == 7 || node->type == 12 || node->type == 13) {
                if (Vec_Length_80046638(d->vx, d->vy, d->vz) < obj->radius + self->shape->radius) {
                    node->shape->contact = 0xB0000000;
                    self->shape->contact = 0xB0000000;
                }

                continue;
            }

            dist = Vec_Length_80046638(d->vx, 0, d->vz);
            h = obj->height;
            // sh is overwritten unread below; the store shapes register use, needed for the byte match
            if ((sh = node->type) == 1 && (D_800EC2A0_player.stateFlags & 0xF0) == 0x80) {
                h = h / 3;
            }

            if (dist >= obj->radius + self->shape->radius) continue;
            sh = abs(h / 2);
            dist = self->shape->radius + sh;
            dy = pos[1] - self->shape->y;
            // do/while(0) nesting on these two gotos and on `type != 8` below: control-flow barriers; needed for the byte match
            if (dy >= 0) {
                do { do { if (dy < dist) goto hit; } while (0); } while (0);
            } else {
                do { do { if (self->shape->y - pos[1] < dist) goto hit; } while (0); } while (0);
            }

            continue;
        hit:
            if (type == 6 || type == 7 || type == 12 || type == 13) {
                self->shape->contact = 0x60000000;
                obj = (CollisionShape *)(s32)self->shape->attack;
                obj = (CollisionShape *)((s32)obj << 12);

                if (node->type == 1 && Collision_ReturnZero_80098400() != 0) {
                    self->shape->contact = ((s32)obj & 0xFFFF000) | mkB(node->id);

                    if (self->owner != 0) {
                        self->owner->contact = self->shape->contact;
                    }
                } else {
                    node->shape->contact = ((s32)obj & 0xFFFF000) | mkB(self->id);

                    if (self->owner != 0) {
                        self->owner->contact = 0x60000000;
                    }
                }
            } else if (type == 14) {
                node->shape->contact = 0xE0000000;
            } else if (type == 15) {
                node->shape->contact = 0xF0000000;
            } else {
                do { if (type != 8) goto cont; } while (0);
                // the dead dy stores are needed for the byte match
                if (node->type == 3) {
                    if (node->shape->flags & 0x4000) continue;
                    dy = 0;
                } else {
                    dy = 0;
                }

                if (self->owner != 0 && (self->owner->contact >> 28) == 8) continue;
                nv = 0x80000000;

                if (node->type == 3) {
                    node->shape->contact = (self->id & 0xFFF) | nv;
                    self->shape->contact = (node->id & 0xFFF) | nv;

                    if (self->owner != 0) {
                        self->owner->contact = node->id | nv;
                    }
                }
            }

        cont:;
        } while ((node = node->next) != 0);
    }

    if (!(kind == 5 && type == 6) && self->shape->contact != 0) {
        return 0;
    }

    mode = 0;

    if ((kind == 1 || kind == 5) && (type == 6 || type == 7 || type == 12 || type == 13)) {
        mode = 1;
    } else if (kind == 3 && type == 7) {
        mode = 2;
    } else if (kind == 4 && (self->shape->attack & 0xC00)) {
        mode = 3;
    }

    if (mode != 0) {
        if (type == 7) {
            D_800EC410_game.queryMode = 2;
        } else {
            D_800EC410_game.queryMode = 1;
        }

        sv.vx = x = self->shape->x;
        sv.vy = self->shape->y + self->shape->radius;
        q[1] = sv.vy;
        sv.vz = self->shape->z;
        q[2] = sv.vz;
        q[3] = self->shape->radius;
        q[4] = self->shape->radius * 2;
        D_800B21AC_collisionKind = 6;
        q[0] = x;
        r = Collision_QuerySurface_80078CFC((mode << 16) | self->shape->attack, q, &hit);
        if (r >= 0) {
            if (self->shape->contact == 0) {
                self->shape->contact = 0xA0000000;
            }

            if (hit != 0) {
                k = Collision_HitSurfaceSE_80078868(kind, r);
                if (k != 0x29) {
                    Sound_PlaySEAt_80087AF8(k, &sv);
                }
            }
        }

        D_800EC410_game.queryMode = 0;
    }

    return 0;
}
