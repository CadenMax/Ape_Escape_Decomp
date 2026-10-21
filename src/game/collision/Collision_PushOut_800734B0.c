#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "rccar.h"

typedef struct Obj {
    u8 pad0[0xE];
    s16 surface;                        // 0x0E surface code
    u8 pad10[2];
    u16 shape;                          // 0x12 shape word
} Obj;

typedef struct Ent {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
    Obj *node;                          // 0x0C the floor node found under the probe, 0 = none
} Ent;

typedef struct Mover {
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad18[0x20 - 0x18];
    s16 radius;                         // CollisionShape.radius
    s16 height;                         // CollisionShape.height
    u8 pad24[4];
    u16 node;                           // CollisionShape.node
    u8 pad2A[2];
    u32 contact;                        // CollisionShape.contact
} Mover;

typedef struct Res {
    s32 r0;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 r4;
    s32 r5;
} Res;

extern Ent *D_800B2190_collisionProbes;
extern s32 *D_800B2194_collisionPos;
extern u8 *D_800B21A0_collisionSkip;
extern u16 D_800B21A4_collisionObjTests;
extern s16 D_800B21A6_collisionCurObj;
extern s32 (*D_800B21C0_gridShapeFns[])(Ent *, s32 *, s32 *);
extern s32 (*D_800B21E8_objShapeFns[])(RoomObj *, s32 *, s32 *);
extern Game D_800EC410_game;
extern RCCar D_800F5AE0_rcCar;
extern s32 Collision_TopInOrSpansHeight_80073A5C(s16, s16, s16, s16);
extern void RCCar_Remove_8009954C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern int abs(int);

s32 Collision_PushOut_800734B0(s32 ownerType, Mover *o) {
    s32 *q = (s32 *)0x1F8000F0;
    Res *res = (Res *)0x1F800100;
    s32 *acc = (s32 *)0x1F800118;
    SVECTOR sv;
    u32 flags;
    s16 i;
    s32 maxv;
    RoomObj *obj;
    s32 ret;
    s32 (**fp1)(Ent *, s32 *, s32 *);
    Ent *ent;
    s32 (**fp2)(RoomObj *, s32 *, s32 *);
    s32 z;
    u16 objKind;

    flags = 0;
    maxv = 0;
    z = 0;
    acc[0] = 0;
    o->x += o->vx;
    o->z += o->vz;
    acc[2] = 0;
    acc[1] = 0;
    D_800B21A6_collisionCurObj = -0x3E7;
    q[0] = o->radius;
    q[2] = o->height;

    for (i = 0; i < 8; i++) {
        if (D_800B2190_collisionProbes[i].node == 0) {
            continue;
        }

        D_800B2194_collisionPos[0] = o->x + acc[0];
        { s32 *t = D_800B2194_collisionPos + 1; *t = o->y + o->vy + acc[1]; }
        D_800B2194_collisionPos[2] = o->z + acc[2];
        q[1] = (s16)D_800B2190_collisionProbes[i].node->shape;
        fp1 = (s32 (**)(Ent *, s32 *, s32 *))((u8 *)D_800B21C0_gridShapeFns + ((D_800B2190_collisionProbes[i].node->shape & 0xF000) >> 10));
        *(s32 *)res = 0;
        ent = &D_800B2190_collisionProbes[i];
        res->r5 = 0;
        res->r4 = 0;
        res->r3 = 0;
        res->r2 = 0;
        res->r1 = 0;

        if ((*fp1)(ent, q, (s32 *)res) == 0) {
            continue;
        }

        if (i == 7) {
            o->vy += res->r3;

            if (res->r3 != 0) {
                // goto, not an inline block + continue: that shifts the register allocation -- needed for the byte match
                goto maxcheck;
            }
        }

        acc[2] += res->r2;
        acc[0] += res->r0;
        flags = D_800B2190_collisionProbes[i].node->surface | 0xA0000000;
        continue;
    maxcheck:
        if (maxv < res->r3) {
            maxv = res->r3;
        }
    }

    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        D_800B21A6_collisionCurObj = i;

        if (D_800B21A0_collisionSkip[i] != 0) {
            continue;
        }

        D_800B21A4_collisionObjTests++;
        D_800B2194_collisionPos[0] = o->x + acc[0];
        { s32 *t = D_800B2194_collisionPos + 1; *t = o->y + o->vy + acc[1]; }
        D_800B2194_collisionPos[2] = o->z + acc[2];
        q[1] = D_800EC410_game.roomObjs[i].shape;
        fp2 = (s32 (**)(RoomObj *, s32 *, s32 *))((u8 *)D_800B21E8_objShapeFns + ((D_800EC410_game.roomObjs[i].shape & 0xF000) >> 10));
        res->r0 = 0;
        res->r5 = 0;
        res->r4 = 0;
        res->r3 = 0;
        res->r2 = 0;
        res->r1 = 0;

        if ((*fp2)(&D_800EC410_game.roomObjs[i], q, (s32 *)res) == 0) {
            continue;
        }

        if (z < res->r3 &&
            Collision_TopInOrSpansHeight_80073A5C(D_800B2194_collisionPos[1], o->height, D_800EC410_game.roomObjs[i].y + res->r4, D_800EC410_game.roomObjs[i].sizeY + res->r5)) {
            o->vy += res->r3;
        } else {
            acc[0] += res->r0;
            acc[2] += res->r2;
        }

        obj = (RoomObj *)(i * 56 + (s32)D_800EC410_game.roomObjs);
        objKind = obj->kind;
        flags = obj->surface | 0xA0000000;

        if ((u8)objKind == 1) {
            flags |= 0x08000000;
        }

        if (objKind == 1) {
            obj->unk32 = o->node;
            o->contact = flags | 0xA0000000;
        }
    }

    o->x += acc[0];
    o->z += acc[2];

    if (acc[0] != 0 || acc[2] != 0 || flags != 0) {
        // ownerType 2 pushed more than 0x60 on x or z: RCCar_Remove, SE 0x79 and effect 0x102 at the car
        if (ownerType == 2 && (abs(acc[0]) >= 0x61 || abs(acc[2]) >= 0x61)) {
            acc[2] = 0;
            acc[0] = 0;
            RCCar_Remove_8009954C();
            Sound_PlaySE_800878D0(0x79);
            sv.vx = D_800F5AE0_rcCar.posX;
            sv.vy = D_800F5AE0_rcCar.posY;
            sv.vz = D_800F5AE0_rcCar.posZ;
            Effect_Spawn_80069918(0x102, &sv);
        }

        o->contact = flags;

        if (acc[0] != 0) {
            o->vx += acc[0];
        }

        if (acc[2] != 0) {
            o->vz += acc[2];
        }
    }

    if (maxv < z) return z;
    return maxv;
}
