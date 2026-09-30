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

typedef struct StructC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} StructC;

typedef struct {
    SVECTOR v[4];
} Dirs;

#define ABS(x) ((x) >= 0 ? (x) : -(x))
extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198;
extern Dirs D_800A5E64;
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);
extern s32 Collision_DiagonalDistance_80077518(s32, StructB *, StructA *, s32 *);
extern s32 Collision_DiagonalOrient_800777AC(s32);

s32 Collision_ShapeDiagonal_800744FC(StructA *arg0, StructC *arg1, s32 *arg2) {
    Dirs dirs;
    s32 *pos = (s32 *)0x1F800124;
    s16 w;
    s16 d;
    s32 r;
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
    s32 e1, e2, e3;

    dirs = D_800A5E64;
    w = arg0->unk6 + arg1->unk0;
    d = arg0->unkA + arg1->unk0;
    if (D_800B2194_collisionPos->unk0 > arg0->unk0 + w || arg0->unk0 - w > D_800B2194_collisionPos->unk0 ||
        D_800B2194_collisionPos->unk8 > arg0->unk4 + d || arg0->unk4 - d > D_800B2194_collisionPos->unk8) {
        return 0;
    }
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, arg1->unk8, arg0->unk2, arg0->unk8) == 0) {
        return 0;
    }
    r = Collision_DiagonalDistance_80077518(arg1->unk4, D_800B2194_collisionPos, arg0, pos);
    if (arg1->unk0 + 0x20 < r) {
        return 0;
    }
    e1 = ABS(pos[0] - arg0->unk0);
    if (arg0->unk6 + arg0->unkA >= (e3 = e1 + ABS(pos[2] - arg0->unk4))) {
        side = Collision_DiagonalOrient_800777AC(arg1->unk4);
        dx = D_800B2194_collisionPos->unk0 - arg0->unk0;
        dz = D_800B2194_collisionPos->unk8 - arg0->unk4;
        q = ((dx * arg0->unkA / arg0->unk6 < dz) << 1) | (dx * -arg0->unkA / arg0->unk6 < dz);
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
        if (r == 0) {
            q = 4;
        }
        if (q == 0 || q == 3) {
            arg2[2] = arg0->unk4 - D_800B2194_collisionPos->unk8;
            arg2[2] = (D_800B2194_collisionPos->unk8 < arg0->unk4) ? arg2[2] - d : arg2[2] + d;
        } else if (q == 1 || q == 2) {
            arg2[0] = arg0->unk0 - D_800B2194_collisionPos->unk0;
            arg2[0] = (D_800B2194_collisionPos->unk0 < arg0->unk0) ? arg2[0] - w : arg2[0] + w;
        } else {
            ux = dirs.v[side].vx / 2048;
            uz = dirs.v[side].vz / 2048;
            ax = ABS(pos[0] - D_800B2194_collisionPos->unk0);
            az = ABS(pos[2] - D_800B2194_collisionPos->unk8);
            if (r > 0) {
                arg2[0] = ux * (ax * (arg1->unk0 + 0x20) / r - ax);
                arg2[2] = uz * (az * (arg1->unk0 + 0x20) / r - az);
            } else if (r == 0) {
                arg2[0] = ux * arg1->unk0 * 71 / 100;
                arg2[2] = uz * arg1->unk8 * 71 / 100;
            } else {
                arg2[0] = ux * (ax * (arg1->unk0 + 0x20) / r + ax);
                arg2[2] = uz * (az * (arg1->unk0 + 0x20) / r + az);
            }
        }
        if (D_800B2194_collisionPos->unk4 - arg1->unk8 < arg0->unk2 && arg0->unk2 - arg0->unk8 < D_800B2194_collisionPos->unk4) {
            if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, arg0) && Collision_InsideBoxXZ_80073BC4(D_800B2198, arg0) && r < 0) {
                arg2[3] = arg0->unk2 - (D_800B2194_collisionPos->unk4 - arg1->unk8);
            }
        }
        return 1;
    }
    return 0;
}
