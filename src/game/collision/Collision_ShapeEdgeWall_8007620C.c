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

// Grid-cell shapes 6/7 (D_800B21C0_gridShapeFns): wall along a cell edge 0x100 from the centre (shape 6), or two walls meeting at a corner (7), pushes to radius + 0xC.
s32 Collision_ShapeEdgeWall_8007620C(StructA *wall, StructC *query, StructC *out) {
    s32 d;
    s32 flags;
    s32 dx;
    s32 dz;
    s32 mode;
    s32 cx;
    s32 cz;
    s32 hi;
    s32 lo;
    s32 w;

    d = query->unk0 + 0xC;
    flags = query->unk4;

    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->unk8, wall->y, wall->sizeY) == 0) {
        return 0;
    }

    dz = D_800B2194_collisionPos->z - wall->z;
    dx = D_800B2194_collisionPos->x - wall->x;

    if ((flags & 0xF000) == 0x6000) {
        switch (flags & 0xF00) {
        case 0:
            cz = -0x100;
            mode = 2;
            break;
        case 0x400:
            cx = -0x100;
            mode = 1;
            break;
        case 0x800:
            cz = 0x100;
            mode = 2;
            break;
        case 0xC00:
            cx = 0x100;
            mode = 1;
            break;
        }
    } else {
        switch (flags & 0xF00) {
        case 0:
            cx = -0x100;
            cz = cx;
            mode = 2;
            if (dx < dz) mode = 1;
            break;
        case 0x400:
            cx = -0x100;
            cz = 0x100;
            mode = 1;
            if (-dx < dz) mode = 2;
            break;
        case 0x800:
            cx = 0x100;
            cz = cx;
            mode = 1;
            if (dx < dz) mode = 2;
            break;
        case 0xC00:
            cx = 0x100;
            cz = -0x100;
            mode = 2;
            if (-dx < dz) mode = 1;
            break;
        }
    }

    if (mode == 1) {
        w = wall->sizeZ + d;
        if (w < dz || dz < -w || cx + d < dx || dx < cx - d) return 0;

        if (dx <= cx) {
            out->unk0 = (cx - d) - dx;
        } else {
            out->unk0 = (cx + d) - dx;
        }
    } else if (mode == 2) {
        w = wall->sizeX + d;
        if (w < dx || dx < -w || cz + d < dz || dz < cz - d) return 0;

        if (dz <= cz) {
            out->unk8 = (cz - d) - dz;
        } else {
            out->unk8 = (cz + d) - dz;
        }
    } else if (mode == 3) {
        out->unk0 = ((cx < dx) ? cx + d : cx - d) - dx;
        out->unk8 = ((cz < dz) ? cz + d : cz - d) - dz;
    }

    return mode;
}
