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
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, wall->unk2, wall->unk8) == 0) {
        return 0;
    }
    dz = D_800B2194_collisionPos->unk8 - wall->unk4;
    dx = D_800B2194_collisionPos->unk0 - wall->unk0;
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
        if (r + 0xC >= dx && dx >= -(r + 0xC) && wall->unkA >= dz && dz >= -wall->unkA) {
            if (dx > 0) {
                out->unk0 = (r + 0xC) - dx;
            } else {
                out->unk0 = -(r + 0xC) - dx;
            }
        } else {
            return 0;
        }
    } else if (mode == 2) {
        if (r + 0xC >= dz && dz >= -(r + 0xC) && wall->unk6 >= dx && dx >= -wall->unk6) {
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
