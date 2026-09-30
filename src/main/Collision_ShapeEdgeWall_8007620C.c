#include "ctx.h"

typedef struct StructA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} StructA;

typedef struct StructB {
    s32 unk0;
    void *unk4;
    s32 unk8;
} StructB;

typedef struct StructC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} StructC;

extern StructB *D_800B2194_collisionPos;
extern s32 Collision_OverlapsHeight_800504B0(void *arg0, s32 arg1, s16 arg2, s32 arg3);

// Grid-cell shapes 6/7 (D_800B21C0_gridShapeFns): wall along a cell edge 0x100 from the centre (shape 6), or two walls meeting at a corner (7), pushes to radius + 0xC.
s32 Collision_ShapeEdgeWall_8007620C(StructA *arg0, StructC *arg1, StructC *arg2) {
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

    d = arg1->unk0 + 0xC;
    flags = arg1->unk4;
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, arg1->unk8, arg0->unk2, arg0->unk8) == 0) {
        return 0;
    }
    dz = D_800B2194_collisionPos->unk8 - arg0->unk4;
    dx = D_800B2194_collisionPos->unk0 - arg0->unk0;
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
        w = arg0->unkA + d;
        if (w < dz || dz < -w || cx + d < dx || dx < cx - d) return 0;
        if (dx <= cx) {
            arg2->unk0 = (cx - d) - dx;
        } else {
            arg2->unk0 = (cx + d) - dx;
        }
    } else if (mode == 2) {
        w = arg0->unk6 + d;
        if (w < dx || dx < -w || cz + d < dz || dz < cz - d) return 0;
        if (dz <= cz) {
            arg2->unk8 = (cz - d) - dz;
        } else {
            arg2->unk8 = (cz + d) - dz;
        }
    } else if (mode == 3) {
        arg2->unk0 = ((cx < dx) ? cx + d : cx - d) - dx;
        arg2->unk8 = ((cz < dz) ? cz + d : cz - d) - dz;
    }
    return mode;
}
