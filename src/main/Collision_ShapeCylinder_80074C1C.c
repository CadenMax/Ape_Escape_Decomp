#include "ctx.h"
#include "game.h"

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
} StructC;

extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198;
extern Game D_800EC410_game;
extern s16 D_800B21AA;
extern s16 D_800B21A6;
extern s16 D_800B21AC;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 func_800303E0(s32);
extern s32 Collision_OverlapsHeight_800504B0(s32, s32, s32, s32);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *, StructA *);
extern s32 Ground_HalfPlaneGate_8004FF40(StructA *, StructB *);
extern void Player_SetClimb_80066E88(s32, s32, s32, s32, s32, s32);
extern s32 Collision_ShapeCurvedRamp_80076B28(StructA *, StructC *, s32 *);
extern s32 Collision_ShapeLyingCylinder_80075690(StructA *, StructC *, s32 *);
extern s32 func_80075AA0(StructA *, StructC *, s32 *);
extern s32 Collision_ShapeSegment_80076EE0(StructA *, StructC *, s32 *);

s32 Collision_ShapeCylinder_80074C1C(StructA *arg0, StructC *arg1, s32 *arg2) {
    s32 r;
    s32 dist;
    s32 t;
    s32 l;
    s32 dx;
    s32 dz;
    s16 w;
    s16 d;
    StructB *P;

    r = arg1->unk0;
    switch (arg1->unk4 & 0xFF) {
    case 0x36:
    case 0x44:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
        dist = func_800303E0((arg0->unk0 - D_800B2194_collisionPos->unk0) * (arg0->unk0 - D_800B2194_collisionPos->unk0) +
                             (arg0->unk4 - D_800B2194_collisionPos->unk8) * (arg0->unk4 - D_800B2194_collisionPos->unk8));
        if (dist == 0) {
            dist = 1;
        }
        if (D_800B2194_collisionPos->unk4 < arg0->unk2 - arg0->unk8 + 0x40) {
            return 0;
        }
        if (arg0->unk2 < D_800B2194_collisionPos->unk4 - arg1->unk8) {
            return 0;
        }
        r = arg0->unk6 * 75 / 1000;
        if (r < 0x40) {
            r = 0x40;
        }
        t = arg0->unk6 - dist;
        if (t >= 0 ? r < t : r < dist - arg0->unk6) {
            return 0;
        }
        if ((u32)((arg1->unk4 & 0xFF) - 0x4E) < 4) {
            if (Ground_HalfPlaneGate_8004FF40(arg0, D_800B2194_collisionPos) == 0) {
                return 0;
            }
        }
        if (dist < arg0->unk6) {
            dx = (arg0->unk6 - r) * (D_800B2194_collisionPos->unk0 - arg0->unk0) * 100 / dist / 100;
            dz = (arg0->unk6 - r) * (D_800B2194_collisionPos->unk8 - arg0->unk4) * 100 / dist / 100;
        } else {
            dx = (arg0->unk6 + r) * (D_800B2194_collisionPos->unk0 - arg0->unk0) * 100 / dist / 100;
            dz = (arg0->unk6 + r) * (D_800B2194_collisionPos->unk8 - arg0->unk4) * 100 / dist / 100;
        }
        arg2[0] = arg0->unk0 + dx - D_800B2194_collisionPos->unk0;
        arg2[2] = arg0->unk4 + dz - D_800B2194_collisionPos->unk8;
        return 1;
    case 0x3B:
    case 0x59:
        if (D_800EC410_game.playerMode == 5) {
            if (D_800B21AA == D_800B21A6 && D_800B21AC == 1) {
                D_800EC2F8_playerFloorObj = D_800B21A6;
            }
            break;
        }
        dist = func_800303E0((arg0->unk0 - D_800B2194_collisionPos->unk0) * (arg0->unk0 - D_800B2194_collisionPos->unk0) +
                             (arg0->unk4 - D_800B2194_collisionPos->unk8) * (arg0->unk4 - D_800B2194_collisionPos->unk8));
        if (dist == 0) {
            dist = 1;
        }
        if (!(dist < r + arg0->unk6)) {
            return 0;
        }
        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, arg1->unk8, arg0->unk2, arg0->unk8) == 0) {
            break;
        }
        if (D_800B21AC == 1) {
            if ((arg1->unk4 & 0xFF) == 0x3B) {
                Player_SetClimb_80066E88(arg0->unk0, arg0->unk2, arg0->unk4, arg0->unk6, arg0->unk8, 1);
            } else {
                Player_SetClimb_80066E88(arg0->unk0, arg0->unk2, arg0->unk4, arg0->unk6, arg0->unk8, 0);
            }
            D_800EC2F8_playerFloorObj = D_800B21A6;
        }
        dx = (r + arg0->unk6) * (D_800B2194_collisionPos->unk0 - arg0->unk0) * 100 / dist / 100;
        dz = (r + arg0->unk6) * (D_800B2194_collisionPos->unk8 - arg0->unk4) * 100 / dist / 100;
        arg2[0] = arg0->unk0 + dx - D_800B2194_collisionPos->unk0;
        arg2[2] = arg0->unk4 + dz - D_800B2194_collisionPos->unk8;
        if (D_800B2194_collisionPos->unk4 - arg1->unk8 < arg0->unk2) {
            if (arg0->unk2 - arg0->unk8 < D_800B2194_collisionPos->unk4) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2198, arg0) && dist < arg0->unk6) {
                    arg2[3] = arg0->unk2 - (D_800B2194_collisionPos->unk4 - arg1->unk8);
                }
            }
        }
        return 2;
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
        return Collision_ShapeCurvedRamp_80076B28(arg0, arg1, arg2);
    case 0x24:
    case 0x25:
        w = arg0->unk6 + arg1->unk0;
        d = arg0->unkA + arg1->unk0;
        if (D_800B2194_collisionPos->unk0 > arg0->unk0 + w || D_800B2194_collisionPos->unk0 < arg0->unk0 - w ||
            arg0->unk4 + d < D_800B2194_collisionPos->unk8 || D_800B2194_collisionPos->unk8 < arg0->unk4 - d) {
            return 0;
        }
        return Collision_ShapeLyingCylinder_80075690(arg0, arg1, arg2);
    case 0x53:
        w = arg0->unk6 + arg1->unk0;
        d = arg0->unkA + (s16)(arg1->unk0 + 0x100);
        if (D_800B2194_collisionPos->unk0 > arg0->unk0 + w || D_800B2194_collisionPos->unk0 < arg0->unk0 - w ||
            arg0->unk4 + d < D_800B2194_collisionPos->unk8 || D_800B2194_collisionPos->unk8 < arg0->unk4 - d) {
            return 0;
        }
        return func_80075AA0(arg0, arg1, arg2);
    case 0x54:
        w = arg0->unk6 + (s16)(arg1->unk0 + 0x100);
        d = arg0->unkA + arg1->unk0;
        P = D_800B2194_collisionPos;
        if (arg0->unk0 + w < D_800B2194_collisionPos->unk0 || D_800B2194_collisionPos->unk0 < arg0->unk0 - w ||
            arg0->unk4 + d < P->unk8 || D_800B2194_collisionPos->unk8 < arg0->unk4 - d) {
            return 0;
        }
        return func_80075AA0(arg0, arg1, arg2);
    case 0x52:
        return Collision_ShapeSegment_80076EE0(arg0, arg1, arg2);
    default:
        dist = func_800303E0((arg0->unk0 - D_800B2194_collisionPos->unk0) * (arg0->unk0 - D_800B2194_collisionPos->unk0) +
                             (arg0->unk4 - D_800B2194_collisionPos->unk8) * (arg0->unk4 - D_800B2194_collisionPos->unk8));
        if (dist == 0) {
            dist = 1;
        }
        if (!(dist < r + arg0->unk6)) {
            return 0;
        }
        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, arg1->unk8, arg0->unk2, arg0->unk8) == 0) {
            return 0;
        }
        l = r + arg0->unk6;
        if (l > 0x1000) {
            dx = l * (D_800B2194_collisionPos->unk0 - arg0->unk0) / dist;
            dz = l * (D_800B2194_collisionPos->unk8 - arg0->unk4) / dist;
        } else {
            dx = l * (D_800B2194_collisionPos->unk0 - arg0->unk0) * 100 / dist / 100;
            dz = l * (D_800B2194_collisionPos->unk8 - arg0->unk4) * 100 / dist / 100;
        }
        arg2[0] = arg0->unk0 + dx - D_800B2194_collisionPos->unk0;
        arg2[2] = arg0->unk4 + dz - D_800B2194_collisionPos->unk8;
        if (D_800B2194_collisionPos->unk4 - arg1->unk8 < arg0->unk2) {
            if (arg0->unk2 - arg0->unk8 < D_800B2194_collisionPos->unk4) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2198, arg0) && dist < arg0->unk6) {
                    arg2[3] = arg0->unk2 - (D_800B2194_collisionPos->unk4 - arg1->unk8);
                }
            }
        }
        return 1;
    }
    return 0;
}
