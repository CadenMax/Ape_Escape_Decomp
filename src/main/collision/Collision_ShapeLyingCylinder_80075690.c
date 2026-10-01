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
extern s32 func_800303E0(s32);
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);

s32 Collision_ShapeLyingCylinder_80075690(StructA *cyl, StructD *query, s32 *out) {
    s16 w;
    s16 d;
    s32 r;
    s32 dx;
    s32 dz;
    s16 side;

    w = cyl->sizeX + query->radius;
    d = cyl->sizeZ + query->radius;
    if (query->subShape == 0x24) {
        if (ABS(cyl->z - D_800B2194_collisionPos->z) > cyl->sizeZ) {
            return 0;
        }
        r = func_800303E0(cyl->sizeZ * cyl->sizeZ - (cyl->z - D_800B2194_collisionPos->z) * (cyl->z - D_800B2194_collisionPos->z));
    } else if (query->subShape == 0x53) {
        r = func_800303E0(cyl->sizeZ * cyl->sizeZ - (cyl->z - D_800B2194_collisionPos->z) * (cyl->z - D_800B2194_collisionPos->z));
    } else if (query->subShape == 0x25) {
        if (ABS(cyl->x - D_800B2194_collisionPos->x) > cyl->sizeX) {
            return 0;
        }
        r = func_800303E0(cyl->sizeX * cyl->sizeX - (cyl->x - D_800B2194_collisionPos->x) * (cyl->x - D_800B2194_collisionPos->x));
    } else {
        r = func_800303E0(cyl->sizeX * cyl->sizeX - (cyl->x - D_800B2194_collisionPos->x) * (cyl->x - D_800B2194_collisionPos->x));
    }
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->height, cyl->y + r, r * 2) == 0) {
        return 0;
    }
    dx = D_800B2194_collisionPos->x - cyl->x;
    dz = D_800B2194_collisionPos->z - cyl->z;
    if (ABS(dx) > cyl->sizeX && ABS(dz) > cyl->sizeZ) {
        dx = (dx > cyl->sizeX) ? dx - cyl->sizeX : dx + cyl->sizeX;
        dz = (dz > cyl->sizeZ) ? dz - cyl->sizeZ : dz + cyl->sizeZ;
        side = ((dx < dz) << 1) | (-dx < dz);
    } else {
        side = ((dx * cyl->sizeZ / cyl->sizeX < dz) << 1) | (dx * -cyl->sizeZ / cyl->sizeX < dz);
    }
    if (side == 0 || side == 3) {
        out[2] = cyl->z - D_800B2194_collisionPos->z;
        out[2] = (D_800B2194_collisionPos->z < cyl->z) ? out[2] - d : out[2] + d;
    } else if (side == 1 || side == 2) {
        out[0] = cyl->x - D_800B2194_collisionPos->x;
        out[0] = (D_800B2194_collisionPos->x < cyl->x) ? out[0] - w : out[0] + w;
    }
    if (D_800B2194_collisionPos->y - query->height < cyl->y + r && cyl->y - r < D_800B2194_collisionPos->y) {
        if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, cyl) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, cyl)) {
            out[3] = cyl->y + r - (D_800B2194_collisionPos->y - query->height);
            out[5] = r;
            out[4] = r;
        }
    }
    return 1;
}
