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

typedef struct {
    SVECTOR v[4];
} Dirs;

#define ABS(x) ((x) >= 0 ? (x) : -(x))
extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198_collisionPrev;
extern Dirs D_800A5E64_diagonalDirs;
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);
extern s32 Collision_DiagonalDistance_80077518(s32, StructB *, StructA *, s32 *);
extern s32 Collision_DiagonalOrient_800777AC(s32);

s32 Collision_ShapeDiagonal_800744FC(StructA *shape, StructC *query, s32 *out) {
    Dirs dirs;
    s32 *foot = (s32 *)0x1F800124;
    s16 w;
    s16 d;
    s32 dist;
    s16 side;
    s32 dx;
    s32 dz;
    s32 a;
    s32 b;
    s16 q;
    s32 ax;
    s32 az;
    s32 ux;
    s32 uz;
    StructB *p;
    s32 e1, e3;

    dirs = D_800A5E64_diagonalDirs;
    w = shape->sizeX + query->radius;
    d = shape->sizeZ + query->radius;

    if (D_800B2194_collisionPos->x > shape->x + w || shape->x - w > D_800B2194_collisionPos->x ||
        D_800B2194_collisionPos->z > shape->z + d || shape->z - d > D_800B2194_collisionPos->z) {
        return 0;
    }

    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->height, shape->y, shape->sizeY) == 0) {
        return 0;
    }

    dist = Collision_DiagonalDistance_80077518(query->shape, D_800B2194_collisionPos, shape, foot);
    if (query->radius + 0x20 < dist) {
        return 0;
    }

    e1 = ABS(foot[0] - shape->x);
    // e3 is never read, but the assignment inside the test is needed for the byte match
    if (shape->sizeX + shape->sizeZ >= (e3 = e1 + ABS(foot[2] - shape->z))) {
        side = Collision_DiagonalOrient_800777AC(query->shape);
        dx = D_800B2194_collisionPos->x - shape->x;
        dz = D_800B2194_collisionPos->z - shape->z;
        q = ((dx * shape->sizeZ / shape->sizeX < dz) << 1) | (dx * -shape->sizeZ / shape->sizeX < dz);

        switch (side) {
        case 0:
            if (q == 0 || q == 2) {
                q = 4;
            }
            break;
        case 1:
            if (q == 2 || q == 3) {
                q = 4;
            }
            break;
        case 2:
            if (q == 1 || q == 3) {
                q = 4;
            }
            break;
        case 3:
            if (q == 0 || q == 1) {
                q = 4;
            }
            break;
        }

        if (dist == 0) {
            q = 4;
        }

        if (q == 0 || q == 3) {
            out[2] = shape->z - D_800B2194_collisionPos->z;
            out[2] = (D_800B2194_collisionPos->z < shape->z) ? out[2] - d : out[2] + d;
        } else if (q == 1 || q == 2) {
            out[0] = shape->x - D_800B2194_collisionPos->x;
            out[0] = (D_800B2194_collisionPos->x < shape->x) ? out[0] - w : out[0] + w;
        } else {
            ux = dirs.v[side].vx / 2048;
            uz = dirs.v[side].vz / 2048;
            ax = ABS(foot[0] - D_800B2194_collisionPos->x);
            az = ABS(foot[2] - D_800B2194_collisionPos->z);

            if (dist > 0) {
                out[0] = ux * (ax * (query->radius + 0x20) / dist - ax);
                out[2] = uz * (az * (query->radius + 0x20) / dist - az);
            } else if (dist == 0) {
                out[0] = ux * query->radius * 71 / 100;
                out[2] = uz * query->height * 71 / 100;
            } else {
                out[0] = ux * (ax * (query->radius + 0x20) / dist + ax);
                out[2] = uz * (az * (query->radius + 0x20) / dist + az);
            }
        }

        if (D_800B2194_collisionPos->y - query->height < shape->y && shape->y - shape->sizeY < D_800B2194_collisionPos->y) {
            if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, shape) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, shape) && dist < 0) {
                out[3] = shape->y - (D_800B2194_collisionPos->y - query->height);
            }
        }

        return 1;
    }

    return 0;
}
