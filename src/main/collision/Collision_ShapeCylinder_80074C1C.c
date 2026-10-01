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
extern StructB *D_800B2198_collisionPrev;
extern Game D_800EC410_game;
extern s16 D_800B21AA_climbObj;
extern s16 D_800B21A6_collisionHitShape;
extern s16 D_800B21AC_collisionKind;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 func_800303E0(s32);
extern s32 Collision_OverlapsHeight_800504B0(s32, s32, s32, s32);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *, StructA *);
extern s32 Ground_HalfPlaneGate_8004FF40(StructA *, StructB *);
extern void Player_SetClimb_80066E88(s32, s32, s32, s32, s32, s32);
extern s32 Collision_ShapeCurvedRamp_80076B28(StructA *, StructC *, s32 *);
extern s32 Collision_ShapeLyingCylinder_80075690(StructA *, StructC *, s32 *);
extern s32 Collision_ShapeLyingTube_80075AA0(StructA *, StructC *, s32 *);
extern s32 Collision_ShapeSegment_80076EE0(StructA *, StructC *, s32 *);

s32 Collision_ShapeCylinder_80074C1C(StructA *cyl, StructC *query, s32 *out) {
    s32 r;
    s32 dist;
    s32 t;
    s32 l;
    s32 dx;
    s32 dz;
    s16 w;
    s16 d;
    StructB *P;

    r = query->unk0;
    switch (query->unk4 & 0xFF) {
    case 0x36:
    case 0x44:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
        dist = func_800303E0((cyl->unk0 - D_800B2194_collisionPos->unk0) * (cyl->unk0 - D_800B2194_collisionPos->unk0) +
                             (cyl->unk4 - D_800B2194_collisionPos->unk8) * (cyl->unk4 - D_800B2194_collisionPos->unk8));
        if (dist == 0) {
            dist = 1;
        }
        if (D_800B2194_collisionPos->unk4 < cyl->unk2 - cyl->unk8 + 0x40) {
            return 0;
        }
        if (cyl->unk2 < D_800B2194_collisionPos->unk4 - query->unk8) {
            return 0;
        }
        r = cyl->unk6 * 75 / 1000;
        if (r < 0x40) {
            r = 0x40;
        }
        t = cyl->unk6 - dist;
        if (t >= 0 ? r < t : r < dist - cyl->unk6) {
            return 0;
        }
        if ((u32)((query->unk4 & 0xFF) - 0x4E) < 4) {
            if (Ground_HalfPlaneGate_8004FF40(cyl, D_800B2194_collisionPos) == 0) {
                return 0;
            }
        }
        if (dist < cyl->unk6) {
            dx = (cyl->unk6 - r) * (D_800B2194_collisionPos->unk0 - cyl->unk0) * 100 / dist / 100;
            dz = (cyl->unk6 - r) * (D_800B2194_collisionPos->unk8 - cyl->unk4) * 100 / dist / 100;
        } else {
            dx = (cyl->unk6 + r) * (D_800B2194_collisionPos->unk0 - cyl->unk0) * 100 / dist / 100;
            dz = (cyl->unk6 + r) * (D_800B2194_collisionPos->unk8 - cyl->unk4) * 100 / dist / 100;
        }
        out[0] = cyl->unk0 + dx - D_800B2194_collisionPos->unk0;
        out[2] = cyl->unk4 + dz - D_800B2194_collisionPos->unk8;
        return 1;
    case 0x3B:
    case 0x59:
        if (D_800EC410_game.playerMode == 5) {
            if (D_800B21AA_climbObj == D_800B21A6_collisionHitShape && D_800B21AC_collisionKind == 1) {
                D_800EC2F8_playerFloorObj = D_800B21A6_collisionHitShape;
            }
            break;
        }
        dist = func_800303E0((cyl->unk0 - D_800B2194_collisionPos->unk0) * (cyl->unk0 - D_800B2194_collisionPos->unk0) +
                             (cyl->unk4 - D_800B2194_collisionPos->unk8) * (cyl->unk4 - D_800B2194_collisionPos->unk8));
        if (dist == 0) {
            dist = 1;
        }
        if (!(dist < r + cyl->unk6)) {
            return 0;
        }
        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, cyl->unk2, cyl->unk8) == 0) {
            break;
        }
        if (D_800B21AC_collisionKind == 1) {
            if ((query->unk4 & 0xFF) == 0x3B) {
                Player_SetClimb_80066E88(cyl->unk0, cyl->unk2, cyl->unk4, cyl->unk6, cyl->unk8, 1);
            } else {
                Player_SetClimb_80066E88(cyl->unk0, cyl->unk2, cyl->unk4, cyl->unk6, cyl->unk8, 0);
            }
            D_800EC2F8_playerFloorObj = D_800B21A6_collisionHitShape;
        }
        dx = (r + cyl->unk6) * (D_800B2194_collisionPos->unk0 - cyl->unk0) * 100 / dist / 100;
        dz = (r + cyl->unk6) * (D_800B2194_collisionPos->unk8 - cyl->unk4) * 100 / dist / 100;
        out[0] = cyl->unk0 + dx - D_800B2194_collisionPos->unk0;
        out[2] = cyl->unk4 + dz - D_800B2194_collisionPos->unk8;
        if (D_800B2194_collisionPos->unk4 - query->unk8 < cyl->unk2) {
            if (cyl->unk2 - cyl->unk8 < D_800B2194_collisionPos->unk4) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, cyl) && dist < cyl->unk6) {
                    out[3] = cyl->unk2 - (D_800B2194_collisionPos->unk4 - query->unk8);
                }
            }
        }
        return 2;
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
        return Collision_ShapeCurvedRamp_80076B28(cyl, query, out);
    case 0x24:
    case 0x25:
        w = cyl->unk6 + query->unk0;
        d = cyl->unkA + query->unk0;
        if (D_800B2194_collisionPos->unk0 > cyl->unk0 + w || D_800B2194_collisionPos->unk0 < cyl->unk0 - w ||
            cyl->unk4 + d < D_800B2194_collisionPos->unk8 || D_800B2194_collisionPos->unk8 < cyl->unk4 - d) {
            return 0;
        }
        return Collision_ShapeLyingCylinder_80075690(cyl, query, out);
    case 0x53:
        w = cyl->unk6 + query->unk0;
        d = cyl->unkA + (s16)(query->unk0 + 0x100);
        if (D_800B2194_collisionPos->unk0 > cyl->unk0 + w || D_800B2194_collisionPos->unk0 < cyl->unk0 - w ||
            cyl->unk4 + d < D_800B2194_collisionPos->unk8 || D_800B2194_collisionPos->unk8 < cyl->unk4 - d) {
            return 0;
        }
        return Collision_ShapeLyingTube_80075AA0(cyl, query, out);
    case 0x54:
        w = cyl->unk6 + (s16)(query->unk0 + 0x100);
        d = cyl->unkA + query->unk0;
        P = D_800B2194_collisionPos;
        if (cyl->unk0 + w < D_800B2194_collisionPos->unk0 || D_800B2194_collisionPos->unk0 < cyl->unk0 - w ||
            cyl->unk4 + d < P->unk8 || D_800B2194_collisionPos->unk8 < cyl->unk4 - d) {
            return 0;
        }
        return Collision_ShapeLyingTube_80075AA0(cyl, query, out);
    case 0x52:
        return Collision_ShapeSegment_80076EE0(cyl, query, out);
    default:
        dist = func_800303E0((cyl->unk0 - D_800B2194_collisionPos->unk0) * (cyl->unk0 - D_800B2194_collisionPos->unk0) +
                             (cyl->unk4 - D_800B2194_collisionPos->unk8) * (cyl->unk4 - D_800B2194_collisionPos->unk8));
        if (dist == 0) {
            dist = 1;
        }
        if (!(dist < r + cyl->unk6)) {
            return 0;
        }
        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, cyl->unk2, cyl->unk8) == 0) {
            return 0;
        }
        l = r + cyl->unk6;
        if (l > 0x1000) {
            dx = l * (D_800B2194_collisionPos->unk0 - cyl->unk0) / dist;
            dz = l * (D_800B2194_collisionPos->unk8 - cyl->unk4) / dist;
        } else {
            dx = l * (D_800B2194_collisionPos->unk0 - cyl->unk0) * 100 / dist / 100;
            dz = l * (D_800B2194_collisionPos->unk8 - cyl->unk4) * 100 / dist / 100;
        }
        out[0] = cyl->unk0 + dx - D_800B2194_collisionPos->unk0;
        out[2] = cyl->unk4 + dz - D_800B2194_collisionPos->unk8;
        if (D_800B2194_collisionPos->unk4 - query->unk8 < cyl->unk2) {
            if (cyl->unk2 - cyl->unk8 < D_800B2194_collisionPos->unk4) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, cyl) && dist < cyl->unk6) {
                    out[3] = cyl->unk2 - (D_800B2194_collisionPos->unk4 - query->unk8);
                }
            }
        }
        return 1;
    }
    return 0;
}
