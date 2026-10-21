#include "ctx.h"

typedef struct StructA {
    s16 x;                              // 0x00 centre x
    s16 y;                              // 0x02 base y; y grows down, so the box spans y - sizeY (top) .. y (Collision_OverlapsHeight_800504B0, Ground_FindFloor_8004D8E0: floor = y - sizeY)
    s16 z;                              // 0x04 centre z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 subShape;                        // 0x10 low byte of RoomObj.shape
} StructA;

typedef struct StructB {
    s32 x;                              // 0x00 world position
    void *y;                            // 0x04 world position
    s32 z;                              // 0x08 world position
} StructB;

typedef struct StructC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} StructC;

extern StructB *D_800B2194_collisionPos;
extern s32 Ground_RampObjHeight_8004F568(StructA *arg0, StructB *arg1);
extern s32 Collision_OverlapsHeight_800504B0(void *arg0, s32 arg1, s16 arg2, s32 arg3);

// Room-object shape 1 (D_800B21E8_objShapeFns): thin wall along z (along x for sub-types 0x4A/0x4C) whose height is Ground_RampObjHeight_8004F568's; pushes out to radius + 0xC.
s32 Collision_ShapeRampWall_800773AC(StructA *obj, StructC *body, StructC *push) {
    StructB *p;
    s32 dist;
    s32 dx;
    s32 dz;
    s32 height;
    s32 mode;

    p = D_800B2194_collisionPos;
    dist = body->unk0 + 0xC;
    dx = p->x - obj->x;
    dz = p->z - obj->z;

    if ((obj->subShape == 0x4A) || (obj->subShape == 0x4C)) {
        height = Ground_RampObjHeight_8004F568(obj, p);
        if (height == 0) {
            return 0;
        }

        mode = 2;

        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, body->unk8, obj->y, height) == 0) {
            return 0;
        }

        if (dz > 0) {
            push->unk8 = dist - dz;
        } else {
            push->unk8 = -dist - dz;
        }
    } else {
        height = Ground_RampObjHeight_8004F568(obj, p);
        if (height == 0) {
            return 0;
        }

        mode = 1;

        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, body->unk8, obj->y, height) == 0) {
            return 0;
        }

        if (dx > 0) {
            push->unk0 = dist - dx;
        } else {
            push->unk0 = -dist - dx;
        }
    }

    return mode;
}
