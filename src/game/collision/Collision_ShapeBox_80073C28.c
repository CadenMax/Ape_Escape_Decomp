#include "ctx.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

typedef struct StructA {
    s16 x;                              // 0x00 centre x
    s16 y;                              // 0x02 base y; y grows down, so the box spans y - sizeY (top) .. y (Collision_OverlapsHeight_800504B0, Ground_FindFloor_8004D8E0: floor = y - sizeY)
    s16 z;                              // 0x04 centre z
    s16 sizeX;                          // 0x06 half-width
    s16 sizeY;                          // 0x08 height
    s16 sizeZ;                          // 0x0A half-depth
} StructA;

typedef struct StructB {
    s32 x;                              // 0x00 world position
    s32 y;                              // 0x04 world position
    s32 z;                              // 0x08 world position
} StructB;

typedef struct StructD {
    u16 radius;                         // 0x00 mover radius (low half of the s32 query word)
    u16 unk2;
    u8 subShape;                        // 0x04 low byte of the shape word
    u8 pad5[3];
    s32 height;                         // 0x08 mover height
} StructD;

extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198_collisionPrev;
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);

s32 Collision_ShapeBox_80073C28(StructA *box, StructD *query, s32 *out) {
    s16 w;
    s16 d;
    s32 dx;
    s32 dz;
    s16 side;

    switch (query->subShape) {
    case 0x3C:
        box->z -= box->sizeZ;
        break;
    case 0x3D:
        box->x -= box->sizeX;
        break;
    case 0x3E:
        box->z += box->sizeZ;
        break;
    case 0x3F:
        box->x += box->sizeX;
        break;
    }

    if (box->sizeX == 0) {
        box->sizeX = 1;
    }

    w = box->sizeX + query->radius;
    d = box->sizeZ + query->radius;

    if (box->x + w < D_800B2194_collisionPos->x || D_800B2194_collisionPos->x < box->x - w
        || box->z + d < D_800B2194_collisionPos->z || D_800B2194_collisionPos->z < box->z - d) {
        return 0;
    }

    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->height, box->y, box->sizeY) != 0) {
        dx = D_800B2194_collisionPos->x - box->x;
        dz = D_800B2194_collisionPos->z - box->z;
        if (ABS(dx) > box->sizeX && ABS(dz) > box->sizeZ) {
            dx = (dx > box->sizeX) ? dx - box->sizeX : dx + box->sizeX;
            dz = (dz > box->sizeZ) ? dz - box->sizeZ : dz + box->sizeZ;
            side = ((dx < dz) << 1) | (-dx < dz);
        } else {
            side = ((dx * box->sizeZ / box->sizeX < dz) << 1) | (dx * -box->sizeZ / box->sizeX < dz);
        }

        if (side == 0 || side == 3) {
            out[2] = box->z - D_800B2194_collisionPos->z;
            out[2] = (D_800B2194_collisionPos->z < box->z) ? out[2] - d : out[2] + d;
        } else if (side == 1 || side == 2) {
            out[0] = box->x - D_800B2194_collisionPos->x;
            out[0] = (D_800B2194_collisionPos->x < box->x) ? out[0] - w : out[0] + w;
        }

        if (D_800B2194_collisionPos->y - query->height < box->y && box->y - box->sizeY < D_800B2194_collisionPos->y) {
            if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, box) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, box)) {
                out[3] = box->y - (D_800B2194_collisionPos->y - query->height);
            }
        }

        return 1;
    }

    return 0;
}
