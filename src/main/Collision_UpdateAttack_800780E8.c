#include "ctx.h"
#include "player.h"
#include "game.h"
#include "rccar.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u16 unk26;
    s32 unk28;
    s32 unk2C;
} Obj;

typedef struct Owner {
    u8 pad0[0x4C];
    s16 unk4C;
    u8 pad4E[2];
    u32 unk50;
    u8 pad54[0x70 - 0x54];
    u32 unk70;
} Owner;

typedef struct Node {
    s16 unk0;
    s16 unk2;
    Obj *unk4;
    Owner *unk8;
    struct Node *unkC;
} Node;

extern Node *D_800B21B8_collisionHead;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Game D_800EC410_game;
extern s16 D_800B21AC_collisionKind;

extern s32 Collision_OwnerType_800788C4(Owner *);
extern s32 Collision_GetCenter_80077C88(s16, Obj *, s16 *);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 func_80098400(void);
extern s32 Collision_QuerySurface_80078CFC(s32, s32 *, s16 *);
extern s32 Collision_HitSurfaceSE_80078868(s16, s16);
extern void Sound_PlaySEAt_80087AF8(s32, SVECTOR *);

extern int abs(int);
static inline u32 mkB(s16 id) { return (id & 0xFFF) | 0xB0000000; }
static inline s16 canHit(Owner *owner, Node *node) {
    return owner == 0 || (owner->unk4C != node->unk2 && node->unk8 == 0) ||
           (owner != node->unk8 && node->unk8 != 0);
}

s32 Collision_UpdateAttack_800780E8(s32 type, Node *self) {
    SVECTOR sv;
    s16 hit;
    VECTOR *d;
    s16 *pos;
    s32 *q;
    Owner *owner;
    s32 kind;
    Node *node;
    Obj *obj;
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
    if (self->unk4->unk2C != 0) {
        return 0;
    }
    owner = self->unk8;
    kind = Collision_OwnerType_800788C4(owner);
    node = D_800B21B8_collisionHead;
    if (node != 0) {
        do {
            if (self == node) continue;
            if (node->unk0 <= 0) continue;
            if (node->unk0 >= 6) continue;
            f = node->unk4->unk2C;
            if (f != 0 && (f >> 28) >= 6 && (f >> 28) != 10) continue;
            if (node->unk0 == 1 && owner != 0 && (owner->unk50 >> 28) == 8) continue;
            if (node->unk8 == (Owner *)&D_800EC2A0_player && owner == (Owner *)&D_800F5AE0_rcCar) continue;
            if (node->unk0 == 3 && owner != (Owner *)&D_800EC2A0_player && owner != (Owner *)&D_800F5AE0_rcCar) continue;
            if (node->unk0 == 4 && kind != 5 && owner != (Owner *)&D_800EC2A0_player && owner != (Owner *)&D_800F5AE0_rcCar) continue;
            if (!canHit(owner, node)) continue;
            obj = node->unk4;
            Collision_GetCenter_80077C88(node->unk0, obj, pos);
            d->vx = pos[0] - self->unk4->unk0;
            d->vy = pos[1] - self->unk4->unk4;
            d->vz = pos[2] - self->unk4->unk8;
            if (node->unk0 == 6 || node->unk0 == 7 || node->unk0 == 12 || node->unk0 == 13) {
                if (Vec_Length_80046638(d->vx, d->vy, d->vz) < obj->unk20 + self->unk4->unk20) {
                    node->unk4->unk2C = 0xB0000000;
                    self->unk4->unk2C = 0xB0000000;
                }
                continue;
            }
            dist = Vec_Length_80046638(d->vx, 0, d->vz);
            h = obj->unk22;
            if ((sh = node->unk0) == 1 && (D_800EC2A0_player.stateFlags & 0xF0) == 0x80) {
                h = h / 3;
            }
            do { if (dist >= obj->unk20 + self->unk4->unk20) goto cont; } while (0);
            do { sh = abs(h / 2); } while (0);
            dist = self->unk4->unk20 + sh;
            dy = pos[1] - self->unk4->unk4;
            if (dy >= 0) {
                do { do { do { if (dy < dist) goto hit; } while (0); } while (0); } while (0);
            } else {
                do { do { do { if (self->unk4->unk4 - pos[1] < dist) goto hit; } while (0); } while (0); } while (0);
            }
            continue;
        hit:
            if (type == 6 || type == 7 || type == 12 || type == 13) {
                self->unk4->unk2C = 0x60000000;
                obj = (Obj *)(s32)self->unk4->unk24;
                obj = (Obj *)((s32)obj << 12);
                if (node->unk0 == 1 && func_80098400() != 0) {
                    self->unk4->unk2C = ((s32)obj & 0xFFFF000) | mkB(node->unk2);
                    if (self->unk8 != 0) {
                        self->unk8->unk50 = self->unk4->unk2C;
                    }
                } else {
                    node->unk4->unk2C = ((s32)obj & 0xFFFF000) | mkB(self->unk2);
                    if (self->unk8 != 0) {
                        self->unk8->unk50 = 0x60000000;
                    }
                }
            } else if (type == 14) {
                node->unk4->unk2C = 0xE0000000;
            } else if (type == 15) {
                node->unk4->unk2C = 0xF0000000;
            } else {
                do { if (type != 8) goto cont; } while (0);
                {
                do {} while (0);
                if (node->unk0 == 3) {
                    if (node->unk4->unk26 & 0x4000) continue;
                    dy = 0;
                } else {
                    dy = 0;
                }
                if (self->unk8 != 0 && (self->unk8->unk50 >> 28) == 8) continue;
                nv = 0x80000000;
                if (node->unk0 == 3) {
                    node->unk4->unk2C = (self->unk2 & 0xFFF) | nv;
                    self->unk4->unk2C = (node->unk2 & 0xFFF) | nv;
                    if (self->unk8 != 0) {
                        self->unk8->unk50 = node->unk2 | nv;
                    }
                }
                }
            }
        cont:;
        } while ((node = node->unkC) != 0);
    }
    if (!(kind == 5 && type == 6) && self->unk4->unk2C != 0) {
        return 0;
    }
    mode = 0;
    if ((kind == 1 || kind == 5) && (type == 6 || type == 7 || type == 12 || type == 13)) {
        mode = 1;
    } else if (kind == 3 && type == 7) {
        mode = 2;
    } else if (kind == 4 && (self->unk4->unk24 & 0xC00)) {
        mode = 3;
    }
    if (mode != 0) {
        if (type == 7) {
            D_800EC410_game.queryMode = 2;
        } else {
            D_800EC410_game.queryMode = 1;
        }
        sv.vx = x = self->unk4->unk0;
        sv.vy = self->unk4->unk4 + self->unk4->unk20;
        q[1] = sv.vy;
        sv.vz = self->unk4->unk8;
        q[2] = sv.vz;
        q[3] = self->unk4->unk20;
        q[4] = self->unk4->unk20 * 2;
        D_800B21AC_collisionKind = 6;
        q[0] = x;
        r = Collision_QuerySurface_80078CFC((mode << 16) | self->unk4->unk24, q, &hit);
        if (r >= 0) {
            if (self->unk4->unk2C == 0) {
                self->unk4->unk2C = 0xA0000000;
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
