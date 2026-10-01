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
extern StructB *D_800B2198_collisionPrev;
extern Dirs D_800A5E64_diagonalDirs;
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);
extern s32 Collision_DiagonalDistance_80077518(s32, StructB *, StructA *, s32 *);
extern s32 Collision_DiagonalOrient_800777AC(s32);

s32 Collision_ShapeDiagonal_800744FC(StructA *shape, StructC *query, s32 *out) {
    Dirs dirs;
    s32 *foot = (s32 *)0x1F800124;
    s16 w;
    s16 d;
    s32 dist;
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

    dirs = D_800A5E64_diagonalDirs;
    w = shape->unk6 + query->unk0;
    d = shape->unkA + query->unk0;
    if (D_800B2194_collisionPos->unk0 > shape->unk0 + w || shape->unk0 - w > D_800B2194_collisionPos->unk0 ||
        D_800B2194_collisionPos->unk8 > shape->unk4 + d || shape->unk4 - d > D_800B2194_collisionPos->unk8) {
        return 0;
    }
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, shape->unk2, shape->unk8) == 0) {
        return 0;
    }
    dist = Collision_DiagonalDistance_80077518(query->unk4, D_800B2194_collisionPos, shape, foot);
    if (query->unk0 + 0x20 < dist) {
        return 0;
    }
    e1 = ABS(foot[0] - shape->unk0);
    if (shape->unk6 + shape->unkA >= (e3 = e1 + ABS(foot[2] - shape->unk4))) {
        side = Collision_DiagonalOrient_800777AC(query->unk4);
        dx = D_800B2194_collisionPos->unk0 - shape->unk0;
        dz = D_800B2194_collisionPos->unk8 - shape->unk4;
        q = ((dx * shape->unkA / shape->unk6 < dz) << 1) | (dx * -shape->unkA / shape->unk6 < dz);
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
        if (dist == 0) {
            q = 4;
        }
        if (q == 0 || q == 3) {
            out[2] = shape->unk4 - D_800B2194_collisionPos->unk8;
            out[2] = (D_800B2194_collisionPos->unk8 < shape->unk4) ? out[2] - d : out[2] + d;
        } else if (q == 1 || q == 2) {
            out[0] = shape->unk0 - D_800B2194_collisionPos->unk0;
            out[0] = (D_800B2194_collisionPos->unk0 < shape->unk0) ? out[0] - w : out[0] + w;
        } else {
            ux = dirs.v[side].vx / 2048;
            uz = dirs.v[side].vz / 2048;
            ax = ABS(foot[0] - D_800B2194_collisionPos->unk0);
            az = ABS(foot[2] - D_800B2194_collisionPos->unk8);
            if (dist > 0) {
                out[0] = ux * (ax * (query->unk0 + 0x20) / dist - ax);
                out[2] = uz * (az * (query->unk0 + 0x20) / dist - az);
            } else if (dist == 0) {
                out[0] = ux * query->unk0 * 71 / 100;
                out[2] = uz * query->unk8 * 71 / 100;
            } else {
                out[0] = ux * (ax * (query->unk0 + 0x20) / dist + ax);
                out[2] = uz * (az * (query->unk0 + 0x20) / dist + az);
            }
        }
        if (D_800B2194_collisionPos->unk4 - query->unk8 < shape->unk2 && shape->unk2 - shape->unk8 < D_800B2194_collisionPos->unk4) {
            if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, shape) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, shape) && dist < 0) {
                out[3] = shape->unk2 - (D_800B2194_collisionPos->unk4 - query->unk8);
            }
        }
        return 1;
    }
    return 0;
}
