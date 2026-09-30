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
s32 Collision_ShapeDiagonalWall_800764E8(StructA *arg0, s32 *arg1, s32 *arg2) {
    s32 *scr;
    s32 r;
    s32 lim;
    s32 dx;
    s32 dz;
    s32 d;
    s32 ax;
    s32 az;

    scr = (s32 *)0x1F800124;
    r = arg1[0];
    lim = r + 0xC;
    dz = D_800B2194_collisionPos->unk8 - arg0->unk4;
    dx = D_800B2194_collisionPos->unk0 - arg0->unk0;
    if (arg0->unk6 + r < dx || dx < -(arg0->unk6 + r) || arg0->unkA + r < dz || dz < -(arg0->unkA + r)
        || Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, arg1[2], arg0->unk2, arg0->unk8) == 0
        || (d = Collision_DiagonalDistance_80077518(arg1[1], D_800B2194_collisionPos, arg0, (s32 *)0x1F800124), lim < ABS(d))) {
        return 0;
    }
    if (d == 0) {
        d = 1;
    }
    ax = scr[0] - D_800B2194_collisionPos->unk0;
    if (ax < 0) {
        ax = D_800B2194_collisionPos->unk0 - scr[0];
    }
    az = scr[2] - D_800B2194_collisionPos->unk8;
    if (az < 0) {
        az = D_800B2194_collisionPos->unk8 - scr[2];
    }
    switch (arg1[1] & 0xF00) {
    case 0:
        if (d > 0) {
            arg2[0] = ax - ax * lim / d;
            arg2[2] = az - az * lim / d;
        } else {
            arg2[0] = -(ax * lim / d + ax);
            arg2[2] = -(az * lim / d + az);
        }
        break;
    case 0x400:
        if (d > 0) {
            arg2[0] = ax - ax * lim / d;
            arg2[2] = az * lim / d - az;
        } else {
            arg2[0] = -(ax * lim / d + ax);
            arg2[2] = az * lim / d + az;
        }
        break;
    case 0x800:
        if (d > 0) {
            arg2[0] = ax * lim / d - ax;
            arg2[2] = az * lim / d - az;
        } else {
            arg2[0] = ax * lim / d + ax;
            arg2[2] = az * lim / d + az;
        }
        break;
    case 0xC00:
        if (d > 0) {
            arg2[0] = ax * lim / d - ax;
            arg2[2] = az - az * lim / d;
        } else {
            arg2[0] = ax * lim / d + ax;
            arg2[2] = -(az * lim / d + az);
        }
        break;
    default:
        return 1;
    }
    return 1;
}
