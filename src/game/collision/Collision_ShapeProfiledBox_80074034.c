#include "ctx.h"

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

typedef struct StructC {
    s32 radius;                         // 0x00 mover radius
    s32 shape;                          // 0x04 shape word of the object tested (bits 12-15 table slot, low byte sub-shape)
    s32 height;                         // 0x08 mover height
    s32 unkC;
} StructC;

extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198_collisionPrev;
extern s32 Ground_TestShape_8004F8A4(s32 arg0, StructA *arg1, s32 *arg2, s32 *arg3);
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);

// Collision shape 2 (both tables): box whose top height comes from the sub-type's profile function (D_800AF260_groundShapes through Ground_TestShape_8004F8A4; sub-types 0x40-0x43 and 7-10 special-cased).
s32 Collision_ShapeProfiledBox_80074034(StructA *box, StructC *query, s32 *out) {
    s32 *top = (s32 *)0x1F800124;
    s32 *pos = (s32 *)0x1F800134;
    s16 w;
    s16 d;
    s32 flags;
    s16 i;
    s32 dx;
    s32 dz;
    s32 a;
    s32 b;
    s16 side;
    StructB *p;

    flags = query->shape;
    w = box->sizeX + query->radius;
    d = box->sizeZ + query->radius;

    if (D_800B2194_collisionPos->x > box->x + w || box->x - w > D_800B2194_collisionPos->x ||
        D_800B2194_collisionPos->z > box->z + d || box->z - d > D_800B2194_collisionPos->z) {
        return 0;
    }

    for (i = 0; i < 3; i++) {
        pos[i] = ((s32 *)D_800B2194_collisionPos)[i];
    }

    if (D_800B2194_collisionPos->x >= box->x + box->sizeX) {
        pos[0] = box->x + box->sizeX - 1;
    } else if (D_800B2194_collisionPos->x <= box->x - box->sizeX) {
        pos[0] = box->x - box->sizeX + 1;
    }

    if (D_800B2194_collisionPos->z >= box->z + box->sizeZ) {
        pos[2] = box->z + box->sizeZ - 1;
    } else if (D_800B2194_collisionPos->z <= box->z - box->sizeZ) {
        pos[2] = box->z - box->sizeZ + 1;
    }

    if (Ground_TestShape_8004F8A4(flags & 0xFF, box, pos, top) != 0) {
        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->height, top[0], top[1]) == 0) {
            return 0;
        }

        p = D_800B2194_collisionPos;
        dx = p->x - box->x;
        dz = p->z - box->z;
        side = ((dx * box->sizeZ / box->sizeX < dz) << 1) | (dx * -box->sizeZ / box->sizeX < dz);
        if (side == 0 || side == 3) {
            out[2] = box->z - p->z;
            out[2] = (p->z < box->z) ? out[2] - d : out[2] + d;
        } else if (side == 1 || side == 2) {
            out[0] = box->x - D_800B2194_collisionPos->x;
            out[0] = (D_800B2194_collisionPos->x < box->x) ? out[0] - w : out[0] + w;
        }

        if ((u32)((flags & 0xFF) - 0x40) < 4) {
            if (D_800B2194_collisionPos->y - query->height < top[0] && top[0] - top[1] < D_800B2194_collisionPos->y) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, box) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, box)) {
                    out[3] = top[0] - (D_800B2194_collisionPos->y - query->height);
                }
            }
        } else {
            if (D_800B2194_collisionPos->y - query->height < top[0] && top[0] - top[1] < D_800B2194_collisionPos->y - query->height && top[0] < D_800B2194_collisionPos->y) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, box) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, box)) {
                    out[3] = top[0] - (D_800B2194_collisionPos->y - query->height);
                }
            }
        }

        if ((u32)((flags & 0xFF) - 7) < 4) {
            a = top[0];
        } else {
            a = top[0] - top[1];
        }

        if (D_800B2194_collisionPos->y - 0x60 < a) {
            if ((u32)((flags & 0xFF) - 0x40) < 4) {
                return 0;
            }

            if ((flags & 0xF00) == 0x800) {
                if (side == 3) return 0;
            } else if ((flags & 0xF00) == 0xC00) {
                if (side == 2) return 0;
            } else if ((flags & 0xF00) == 0x400) {
                if (side == 1) return 0;
            } else if (side == 0) {
                return 0;
            }
        }

        return 1;
    }

    return 0;
}
