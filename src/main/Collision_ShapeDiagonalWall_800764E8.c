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
    s32 unk4;
    s32 unk8;
} StructB;

extern StructB *D_800B2194_collisionPos;
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_DiagonalDistance_80077518(s32, StructB *, StructA *, s32 *);

#define ABS(x) (((x) >= 0) ? (x) : -(x))

// // Grid-cell shape 8 (D_800B21C0_gridShapeFns): thin diagonal wall; pushes out to radius + 0xC along Collision_DiagonalDistance_80077518's signed distance, per orientation (bits 0xF00).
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
    dz = D_800B2194_collisionPos->unk8 - wall->unk4;
    dx = D_800B2194_collisionPos->unk0 - wall->unk0;
    if (wall->unk6 + r < dx || dx < -(wall->unk6 + r) || wall->unkA + r < dz || dz < -(wall->unkA + r)
        || Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query[2], wall->unk2, wall->unk8) == 0
        || (dist = Collision_DiagonalDistance_80077518(query[1], D_800B2194_collisionPos, wall, (s32 *)0x1F800124), lim < ABS(dist))) {
        return 0;
    }
    if (dist == 0) {
        dist = 1;
    }
    ax = foot[0] - D_800B2194_collisionPos->unk0;
    if (ax < 0) {
        ax = D_800B2194_collisionPos->unk0 - foot[0];
    }
    az = foot[2] - D_800B2194_collisionPos->unk8;
    if (az < 0) {
        az = D_800B2194_collisionPos->unk8 - foot[2];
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
