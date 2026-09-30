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
extern StructB *D_800B2198;
extern s32 func_800303E0(s32);
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);

s32 Collision_ShapeLyingCylinder_80075690(StructA *arg0, StructD *arg1, s32 *arg2) {
    s16 w;
    s16 d;
    s32 r;
    s32 dx;
    s32 dz;
    s16 side;

    w = arg0->unk6 + arg1->unk0;
    d = arg0->unkA + arg1->unk0;
    if (arg1->unk4 == 0x24) {
        if (ABS(arg0->unk4 - D_800B2194_collisionPos->unk8) > arg0->unkA) {
            return 0;
        }
        r = func_800303E0(arg0->unkA * arg0->unkA - (arg0->unk4 - D_800B2194_collisionPos->unk8) * (arg0->unk4 - D_800B2194_collisionPos->unk8));
    } else if (arg1->unk4 == 0x53) {
        r = func_800303E0(arg0->unkA * arg0->unkA - (arg0->unk4 - D_800B2194_collisionPos->unk8) * (arg0->unk4 - D_800B2194_collisionPos->unk8));
    } else if (arg1->unk4 == 0x25) {
        if (ABS(arg0->unk0 - D_800B2194_collisionPos->unk0) > arg0->unk6) {
            return 0;
        }
        r = func_800303E0(arg0->unk6 * arg0->unk6 - (arg0->unk0 - D_800B2194_collisionPos->unk0) * (arg0->unk0 - D_800B2194_collisionPos->unk0));
    } else {
        r = func_800303E0(arg0->unk6 * arg0->unk6 - (arg0->unk0 - D_800B2194_collisionPos->unk0) * (arg0->unk0 - D_800B2194_collisionPos->unk0));
    }
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, arg1->unk8, arg0->unk2 + r, r * 2) == 0) {
        return 0;
    }
    dx = D_800B2194_collisionPos->unk0 - arg0->unk0;
    dz = D_800B2194_collisionPos->unk8 - arg0->unk4;
    if (ABS(dx) > arg0->unk6 && ABS(dz) > arg0->unkA) {
        dx = (dx > arg0->unk6) ? dx - arg0->unk6 : dx + arg0->unk6;
        dz = (dz > arg0->unkA) ? dz - arg0->unkA : dz + arg0->unkA;
        side = ((dx < dz) << 1) | (-dx < dz);
    } else {
        side = ((dx * arg0->unkA / arg0->unk6 < dz) << 1) | (dx * -arg0->unkA / arg0->unk6 < dz);
    }
    if (side == 0 || side == 3) {
        arg2[2] = arg0->unk4 - D_800B2194_collisionPos->unk8;
        arg2[2] = (D_800B2194_collisionPos->unk8 < arg0->unk4) ? arg2[2] - d : arg2[2] + d;
    } else if (side == 1 || side == 2) {
        arg2[0] = arg0->unk0 - D_800B2194_collisionPos->unk0;
        arg2[0] = (D_800B2194_collisionPos->unk0 < arg0->unk0) ? arg2[0] - w : arg2[0] + w;
    }
    if (D_800B2194_collisionPos->unk4 - arg1->unk8 < arg0->unk2 + r && arg0->unk2 - r < D_800B2194_collisionPos->unk4) {
        if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, arg0) && Collision_InsideBoxXZ_80073BC4(D_800B2198, arg0)) {
            arg2[3] = arg0->unk2 + r - (D_800B2194_collisionPos->unk4 - arg1->unk8);
            arg2[5] = r;
            arg2[4] = r;
        }
    }
    return 1;
}
