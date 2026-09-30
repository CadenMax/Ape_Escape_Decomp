#include "ctx.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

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
    s16 unk26;
    s32 unk28;
    u32 unk2C;
} Obj;

typedef struct Node {
    s16 unk0;
    s16 unk2;
    Obj *unk4;
    s32 unk8;
    struct Node *unkC;
} Node;

extern Node *D_800B21B8_collisionHead;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern void Collision_GetCenter_80077C88(s16, Obj *, u16 *);
extern void func_800301BC(s32 *, s16 *);
extern void Camera_MoveCurrent_800476B0(s32, s32, s32);

s32 Collision_PushBodies_8007780C(Node *self) {
    Node *node;
    Obj *obj;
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
    if (self->unk4->unk2C != 0) {
        return 0;
    }
    for (node = D_800B21B8_collisionHead; node != 0;) {
        if (self == node) {
            node = node->unkC;
            continue;
        }
        if (node->unk0 <= 0) {
            node = node->unkC;
            continue;
        }
        if (node->unk0 >= 6) {
            goto adv;
        }
        if (node->unk4->unk2C != 0) {
            goto adv;
        }
        if (self->unk0 == 3 && node->unk0 != 1 && node->unk0 != 3 && node->unk0 != 2) {
            goto adv;
        }
        if (self->unk0 == 4) {
            if (node->unk0 == 3) {
                goto adv;
            }
            if (node->unk0 == 4) {
                goto adv;
            }
        }
        if (self->unk0 == 5) {
            if (node->unk0 == 5) {
                goto adv;
            }
            if (node->unk0 == 3) {
                goto adv;
            }
        }
        obj = node->unk4;
        Collision_GetCenter_80077C88(node->unk0, obj, pb);
        for (;;) {
            Collision_GetCenter_80077C88(self->unk0, self->unk4, pa);
            d[0] = (s16)pb[0] - (s16)pa[0];
            d[1] = (s16)pb[1] - (s16)pa[1];
            d[2] = (s16)pb[2] - (s16)pa[2];
            if (Vec_Length_80046638(d[0], 0, d[2]) < obj->unk20 + self->unk4->unk20) {
                s32 lim = abs(self->unk4->unk22 / 2) + abs(obj->unk22 / 2);

                if ((s16)pb[1] - (s16)pa[1] >= 0) {
                    if ((s16)pb[1] - (s16)pa[1] >= lim) {
                        break;
                    }
                } else if ((s16)pa[1] - (s16)pb[1] < lim) {
                } else {
                    break;
                }
                {
                    if ((node->unk0 == 5 && self->unk0 == 4) || (node->unk0 == 4 && self->unk0 == 5) || node->unk0 == 1) {
                        node->unk4->unk2C = (self->unk0 << 28) | self->unk2;
                    }
                    self->unk4->unk2C = (node->unk0 << 28) | node->unk2;
                    if (self->unk0 != 3 || node->unk0 != self->unk0) {
                        func_800301BC(d, out);
                        sx = out[0] >> 10;
                        sz = out[2] >> 10;
                        x = sx;
                        z = sz;
                        if ((u16)(sx + 3) < 7 && (u16)(sz + 3) < 7) {
                            x = (x < 0) ? -4 : 4;
                            z = (z < 0) ? -4 : 4;
                        }
                        if (((self->unk4->unk26 & 0x8000) && (u16)(node->unk0 - 1) < 2) || (self->unk0 == 5 && node->unk0 == 4)) {
                            node->unk4->unk0 += x;
                            node->unk4->unk8 += z;
                            Collision_GetCenter_80077C88(node->unk0, node->unk4, pb);
                            if (node->unk0 == 1) {
                                Camera_MoveCurrent_800476B0(x, 0, z);
                            }
                        } else {
                            self->unk4->unk0 -= x;
                            self->unk4->unk8 -= z;
                        }
                        continue;
                    }
                }
            }
            break;
        }
    adv:
        node = node->unkC;
    }
    return 0;
}
