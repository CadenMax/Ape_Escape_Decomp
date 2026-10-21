#include "ctx.h"

typedef struct StructA {
    s16 x;                              // 0x00 cell-centre x
    s16 y;                              // 0x02 base y; y grows down, so the box spans y - sizeY (top) .. y (Collision_OverlapsHeight_800504B0, Ground_FindFloor_8004D8E0: floor = y - sizeY)
    s16 z;                              // 0x04 cell-centre z
    s16 sizeX;                          // 0x06 the floor node box[0], half-width
    s16 sizeY;                          // 0x08 the floor node box[1], height
    s16 sizeZ;                          // 0x0A the floor node box[2], half-depth
} StructA;

typedef struct StructB {
    s32 x;                              // 0x00 world position
    s32 y;                              // 0x04 world position
    s32 z;                              // 0x08 world position
} StructB;

extern StructB *D_800B2194_collisionPos;
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_DiagonalDistance_80077518(s32, StructB *, StructA *, s32 *);

#define ABS(x) (((x) >= 0) ? (x) : -(x))

// Grid-cell shape 8 (D_800B21C0_gridShapeFns): thin diagonal wall; pushes out to radius + 0xC along Collision_DiagonalDistance_80077518's signed distance, per orientation (bits 0xF00).
s32 Collision_ShapeDiagonalWall_800764E8(StructA *wall, s32 *query, s32 *out) {
    s32 *foot;
    s32 r;
    s32 lim;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 ax;
    s32 az;

    foot = (s32 *)0x1F800124;
    r = query[0];
    lim = r + 0xC;
    dz = D_800B2194_collisionPos->z - wall->z;
    dx = D_800B2194_collisionPos->x - wall->x;
    if (wall->sizeX + r < dx || dx < -(wall->sizeX + r) || wall->sizeZ + r < dz || dz < -(wall->sizeZ + r)
        || Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query[2], wall->y, wall->sizeY) == 0
        || (dist = Collision_DiagonalDistance_80077518(query[1], D_800B2194_collisionPos, wall, (s32 *)0x1F800124), lim < ABS(dist))) {
        return 0;
    }

    if (dist == 0) {
        dist = 1;
    }

    ax = foot[0] - D_800B2194_collisionPos->x;
    if (ax < 0) {
        ax = D_800B2194_collisionPos->x - foot[0];
    }

    az = foot[2] - D_800B2194_collisionPos->z;
    if (az < 0) {
        az = D_800B2194_collisionPos->z - foot[2];
    }

    switch (query[1] & 0xF00) {
    case 0:
        if (dist > 0) {
            out[0] = ax - ax * lim / dist;
            out[2] = az - az * lim / dist;
        } else {
            out[0] = -(ax * lim / dist + ax);
            out[2] = -(az * lim / dist + az);
        }
        break;
    case 0x400:
        if (dist > 0) {
            out[0] = ax - ax * lim / dist;
            out[2] = az * lim / dist - az;
        } else {
            out[0] = -(ax * lim / dist + ax);
            out[2] = az * lim / dist + az;
        }
        break;
    case 0x800:
        if (dist > 0) {
            out[0] = ax * lim / dist - ax;
            out[2] = az * lim / dist - az;
        } else {
            out[0] = ax * lim / dist + ax;
            out[2] = az * lim / dist + az;
        }
        break;
    case 0xC00:
        if (dist > 0) {
            out[0] = ax * lim / dist - ax;
            out[2] = az - az * lim / dist;
        } else {
            out[0] = ax * lim / dist + ax;
            out[2] = -(az * lim / dist + az);
        }
        break;
    default:
        return 1;
    }

    return 1;
}
