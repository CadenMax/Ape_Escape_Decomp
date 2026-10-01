#include "ctx.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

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
    s32 unk4;
    s32 unk8;
} StructB;

typedef struct StructD {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 pad5[3];
    s32 unk8;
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

    w = cyl->unk6 + query->unk0;
    d = cyl->unkA + query->unk0;
    if (query->unk4 == 0x24) {
        if (ABS(cyl->unk4 - D_800B2194_collisionPos->unk8) > cyl->unkA) {
            return 0;
        }
        r = func_800303E0(cyl->unkA * cyl->unkA - (cyl->unk4 - D_800B2194_collisionPos->unk8) * (cyl->unk4 - D_800B2194_collisionPos->unk8));
    } else if (query->unk4 == 0x53) {
        r = func_800303E0(cyl->unkA * cyl->unkA - (cyl->unk4 - D_800B2194_collisionPos->unk8) * (cyl->unk4 - D_800B2194_collisionPos->unk8));
    } else if (query->unk4 == 0x25) {
        if (ABS(cyl->unk0 - D_800B2194_collisionPos->unk0) > cyl->unk6) {
            return 0;
        }
        r = func_800303E0(cyl->unk6 * cyl->unk6 - (cyl->unk0 - D_800B2194_collisionPos->unk0) * (cyl->unk0 - D_800B2194_collisionPos->unk0));
    } else {
        r = func_800303E0(cyl->unk6 * cyl->unk6 - (cyl->unk0 - D_800B2194_collisionPos->unk0) * (cyl->unk0 - D_800B2194_collisionPos->unk0));
    }
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, cyl->unk2 + r, r * 2) == 0) {
        return 0;
    }
    dx = D_800B2194_collisionPos->unk0 - cyl->unk0;
    dz = D_800B2194_collisionPos->unk8 - cyl->unk4;
    if (ABS(dx) > cyl->unk6 && ABS(dz) > cyl->unkA) {
        dx = (dx > cyl->unk6) ? dx - cyl->unk6 : dx + cyl->unk6;
        dz = (dz > cyl->unkA) ? dz - cyl->unkA : dz + cyl->unkA;
        side = ((dx < dz) << 1) | (-dx < dz);
    } else {
        side = ((dx * cyl->unkA / cyl->unk6 < dz) << 1) | (dx * -cyl->unkA / cyl->unk6 < dz);
    }
    if (side == 0 || side == 3) {
        out[2] = cyl->unk4 - D_800B2194_collisionPos->unk8;
        out[2] = (D_800B2194_collisionPos->unk8 < cyl->unk4) ? out[2] - d : out[2] + d;
    } else if (side == 1 || side == 2) {
        out[0] = cyl->unk0 - D_800B2194_collisionPos->unk0;
        out[0] = (D_800B2194_collisionPos->unk0 < cyl->unk0) ? out[0] - w : out[0] + w;
    }
    if (D_800B2194_collisionPos->unk4 - query->unk8 < cyl->unk2 + r && cyl->unk2 - r < D_800B2194_collisionPos->unk4) {
        if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, cyl) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, cyl)) {
            out[3] = cyl->unk2 + r - (D_800B2194_collisionPos->unk4 - query->unk8);
            out[5] = r;
            out[4] = r;
        }
    }
    return 1;
}
