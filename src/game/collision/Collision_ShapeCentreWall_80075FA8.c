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
    void *y;                            // 0x04 world position
    s32 z;                              // 0x08 world position
} StructB;

typedef struct StructC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} StructC;

extern StructB *D_800B2194_collisionPos;
extern s32 Collision_OverlapsHeight_800504B0(void *arg0, s32 arg1, s16 arg2, s32 arg3);

// Grid-cell shapes 1 and 5 (D_800B21C0_gridShapeFns): thin wall through the cell centre along x or z (orientation from bits 0xC00, or the side of the diagonal), pushes to radius + 0xC.
s32 Collision_ShapeCentreWall_80075FA8(StructA *wall, StructC *query, StructC *out) {
    s32 r;
    s32 flags;
    s32 dx;
    s32 dz;
    s32 mode;
    s32 dist;

    r = query->unk0;
    flags = query->unk4;

    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->unk8, wall->y, wall->sizeY) == 0) {
        return 0;
    }

    dz = D_800B2194_collisionPos->z - wall->z;
    dx = D_800B2194_collisionPos->x - wall->x;

    if ((flags & 0xF000) == 0x1000) {
        mode = 2;

        if (flags & 0xC00) {
            mode = 1;
        }
    } else {
        switch (flags & 0xF00) {
        case 0:
            mode = 2;
            if (dx < dz) mode = 1;
            break;
        case 0x400:
            mode = 1;
            if (-dx < dz) mode = 2;
            break;
        case 0x800:
            mode = 1;
            if (dx < dz) mode = 2;
            break;
        case 0xC00:
            mode = 2;
            if (-dx < dz) mode = 1;
            break;
        }
    }

    if (mode == 1) {
        if (r + 0xC >= dx && dx >= -(r + 0xC) && wall->sizeZ >= dz && dz >= -wall->sizeZ) {
            if (dx > 0) {
                out->unk0 = (r + 0xC) - dx;
            } else {
                out->unk0 = -(r + 0xC) - dx;
            }
        } else {
            return 0;
        }
    } else if (mode == 2) {
        if (r + 0xC >= dz && dz >= -(r + 0xC) && wall->sizeX >= dx && dx >= -wall->sizeX) {
            if (dz > 0) {
                out->unk8 = (r + 0xC) - dz;
            } else {
                out->unk8 = -(r + 0xC) - dz;
            }
        } else {
            return 0;
        }
    } else if (mode == 3) {
        if (dx > 0) {
            out->unk0 = (r + 0xC) - dx;
        } else {
            out->unk0 = -(r + 0xC) - dx;
        }

        if (dz > 0) {
            out->unk8 = (r + 0xC) - dz;
        } else {
            out->unk8 = -(r + 0xC) - dz;
        }
    }

    return mode;
}
