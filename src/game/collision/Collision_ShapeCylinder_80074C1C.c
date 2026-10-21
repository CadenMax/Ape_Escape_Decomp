#include "ctx.h"
#include "game.h"

typedef struct StructA {
    s16 x;                              // 0x00 centre x
    s16 y;                              // 0x02 base y; y grows down, so the box spans y - sizeY (top) .. y (Collision_OverlapsHeight_800504B0, Ground_FindFloor_8004D8E0: floor = y - sizeY)
    s16 z;                              // 0x04 centre z
    s16 sizeX;                          // 0x06 half-width; the radius for this shape (dist < r + sizeX, Player_SetClimb)
    s16 sizeY;                          // 0x08 height
    s16 sizeZ;                          // 0x0A half-depth
} StructA;

typedef struct StructB {
    s32 x;                              // 0x00 world position
    s32 y;                              // 0x04 world position
    s32 z;                              // 0x08 world position
} StructB;

typedef struct StructC {
    s32 radius;                         // 0x00 mover radius
    s32 shape;                          // 0x04 shape word of the object tested (bits 12-15 table slot, low byte sub-shape)
    s32 height;                         // 0x08 mover height
} StructC;

extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198_collisionPrev;
extern Game D_800EC410_game;
extern s16 D_800B21AA_climbObj;
extern s16 D_800B21A6_collisionCurObj;
extern s16 D_800B21AC_collisionKind;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 SquareRoot0(s32);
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

    r = query->radius;

    switch (query->shape & 0xFF) {
    case 0x36:
    case 0x44:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
        dist = SquareRoot0((cyl->x - D_800B2194_collisionPos->x) * (cyl->x - D_800B2194_collisionPos->x) +
                             (cyl->z - D_800B2194_collisionPos->z) * (cyl->z - D_800B2194_collisionPos->z));

        if (dist == 0) {
            dist = 1;
        }

        if (D_800B2194_collisionPos->y < cyl->y - cyl->sizeY + 0x40) {
            return 0;
        }

        if (cyl->y < D_800B2194_collisionPos->y - query->height) {
            return 0;
        }

        r = cyl->sizeX * 75 / 1000;
        if (r < 0x40) {
            r = 0x40;
        }

        t = cyl->sizeX - dist;
        if (t >= 0 ? r < t : r < dist - cyl->sizeX) {
            return 0;
        }

        if ((u32)((query->shape & 0xFF) - 0x4E) < 4) {
            if (Ground_HalfPlaneGate_8004FF40(cyl, D_800B2194_collisionPos) == 0) {
                return 0;
            }
        }

        if (dist < cyl->sizeX) {
            dx = (cyl->sizeX - r) * (D_800B2194_collisionPos->x - cyl->x) * 100 / dist / 100;
            dz = (cyl->sizeX - r) * (D_800B2194_collisionPos->z - cyl->z) * 100 / dist / 100;
        } else {
            dx = (cyl->sizeX + r) * (D_800B2194_collisionPos->x - cyl->x) * 100 / dist / 100;
            dz = (cyl->sizeX + r) * (D_800B2194_collisionPos->z - cyl->z) * 100 / dist / 100;
        }

        out[0] = cyl->x + dx - D_800B2194_collisionPos->x;
        out[2] = cyl->z + dz - D_800B2194_collisionPos->z;
        return 1;
    case 0x3B:
    case 0x59:
        if (D_800EC410_game.playerMode == 5) {
            if (D_800B21AA_climbObj == D_800B21A6_collisionCurObj && D_800B21AC_collisionKind == 1) {
                D_800EC2F8_playerFloorObj = D_800B21A6_collisionCurObj;
            }
            break;
        }

        dist = SquareRoot0((cyl->x - D_800B2194_collisionPos->x) * (cyl->x - D_800B2194_collisionPos->x) +
                             (cyl->z - D_800B2194_collisionPos->z) * (cyl->z - D_800B2194_collisionPos->z));

        if (dist == 0) {
            dist = 1;
        }

        if (!(dist < r + cyl->sizeX)) {
            return 0;
        }

        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->height, cyl->y, cyl->sizeY) == 0) {
            break;
        }

        if (D_800B21AC_collisionKind == 1) {
            if ((query->shape & 0xFF) == 0x3B) {
                Player_SetClimb_80066E88(cyl->x, cyl->y, cyl->z, cyl->sizeX, cyl->sizeY, 1);
            } else {
                Player_SetClimb_80066E88(cyl->x, cyl->y, cyl->z, cyl->sizeX, cyl->sizeY, 0);
            }

            D_800EC2F8_playerFloorObj = D_800B21A6_collisionCurObj;
        }

        dx = (r + cyl->sizeX) * (D_800B2194_collisionPos->x - cyl->x) * 100 / dist / 100;
        dz = (r + cyl->sizeX) * (D_800B2194_collisionPos->z - cyl->z) * 100 / dist / 100;
        out[0] = cyl->x + dx - D_800B2194_collisionPos->x;
        out[2] = cyl->z + dz - D_800B2194_collisionPos->z;

        if (D_800B2194_collisionPos->y - query->height < cyl->y) {
            if (cyl->y - cyl->sizeY < D_800B2194_collisionPos->y) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, cyl) && dist < cyl->sizeX) {
                    out[3] = cyl->y - (D_800B2194_collisionPos->y - query->height);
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
        w = cyl->sizeX + query->radius;
        d = cyl->sizeZ + query->radius;

        if (D_800B2194_collisionPos->x > cyl->x + w || D_800B2194_collisionPos->x < cyl->x - w ||
            cyl->z + d < D_800B2194_collisionPos->z || D_800B2194_collisionPos->z < cyl->z - d) {
            return 0;
        }

        return Collision_ShapeLyingCylinder_80075690(cyl, query, out);
    case 0x53:
        w = cyl->sizeX + query->radius;
        d = cyl->sizeZ + (s16)(query->radius + 0x100);

        if (D_800B2194_collisionPos->x > cyl->x + w || D_800B2194_collisionPos->x < cyl->x - w ||
            cyl->z + d < D_800B2194_collisionPos->z || D_800B2194_collisionPos->z < cyl->z - d) {
            return 0;
        }

        return Collision_ShapeLyingTube_80075AA0(cyl, query, out);
    case 0x54:
        w = cyl->sizeX + (s16)(query->radius + 0x100);
        d = cyl->sizeZ + query->radius;
        P = D_800B2194_collisionPos;

        if (cyl->x + w < D_800B2194_collisionPos->x || D_800B2194_collisionPos->x < cyl->x - w ||
            cyl->z + d < P->z || D_800B2194_collisionPos->z < cyl->z - d) {
            return 0;
        }

        return Collision_ShapeLyingTube_80075AA0(cyl, query, out);
    case 0x52:
        return Collision_ShapeSegment_80076EE0(cyl, query, out);
    default:
        dist = SquareRoot0((cyl->x - D_800B2194_collisionPos->x) * (cyl->x - D_800B2194_collisionPos->x) +
                             (cyl->z - D_800B2194_collisionPos->z) * (cyl->z - D_800B2194_collisionPos->z));

        if (dist == 0) {
            dist = 1;
        }

        if (!(dist < r + cyl->sizeX)) {
            return 0;
        }

        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->y, query->height, cyl->y, cyl->sizeY) == 0) {
            return 0;
        }

        l = r + cyl->sizeX;
        if (l > 0x1000) {
            dx = l * (D_800B2194_collisionPos->x - cyl->x) / dist;
            dz = l * (D_800B2194_collisionPos->z - cyl->z) / dist;
        } else {
            dx = l * (D_800B2194_collisionPos->x - cyl->x) * 100 / dist / 100;
            dz = l * (D_800B2194_collisionPos->z - cyl->z) * 100 / dist / 100;
        }

        out[0] = cyl->x + dx - D_800B2194_collisionPos->x;
        out[2] = cyl->z + dz - D_800B2194_collisionPos->z;

        if (D_800B2194_collisionPos->y - query->height < cyl->y) {
            if (cyl->y - cyl->sizeY < D_800B2194_collisionPos->y) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, cyl) && dist < cyl->sizeX) {
                    out[3] = cyl->y - (D_800B2194_collisionPos->y - query->height);
                }
            }
        }

        return 1;
    }

    return 0;
}
