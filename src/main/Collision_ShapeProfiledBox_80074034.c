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

extern StructB *D_800B2194_collisionPos;
extern StructB *D_800B2198_collisionPrev;
extern s32 Ground_TestShape_8004F8A4(s32 arg0, StructA *arg1, s32 *arg2, s32 *arg3);
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);

// Collision shape 2 (both tables): box whose top height comes from the sub-type's profile function (D_800AF260_groundShapes through Ground_TestShape_8004F8A4; sub-types 0x40-0x43 and 7-10 special-cased).
s32 Collision_ShapeProfiledBox_80074034(StructA *box, StructC *query, s32 *out) {
    s32 *top = (s32 *)0x1F800124;
    s32 *pos = (s32 *)0x1F800134;
    s16 w;
    s16 d;
    s32 flags;
    s16 i;
    s32 dx;
    s32 dz;
    s32 a;
    s32 b;
    s16 side;
    StructB *p;

    flags = query->unk4;
    w = box->unk6 + query->unk0;
    d = box->unkA + query->unk0;
    if (D_800B2194_collisionPos->unk0 > box->unk0 + w || box->unk0 - w > D_800B2194_collisionPos->unk0 ||
        D_800B2194_collisionPos->unk8 > box->unk4 + d || box->unk4 - d > D_800B2194_collisionPos->unk8) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        pos[i] = ((s32 *)D_800B2194_collisionPos)[i];
    }
    if (D_800B2194_collisionPos->unk0 >= box->unk0 + box->unk6) {
        pos[0] = box->unk0 + box->unk6 - 1;
    } else if (D_800B2194_collisionPos->unk0 <= box->unk0 - box->unk6) {
        pos[0] = box->unk0 - box->unk6 + 1;
    }
    if (D_800B2194_collisionPos->unk8 >= box->unk4 + box->unkA) {
        pos[2] = box->unk4 + box->unkA - 1;
    } else if (D_800B2194_collisionPos->unk8 <= box->unk4 - box->unkA) {
        pos[2] = box->unk4 - box->unkA + 1;
    }
    if (Ground_TestShape_8004F8A4(flags & 0xFF, box, pos, top) != 0) {
        if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, top[0], top[1]) == 0) {
            return 0;
        }
        p = D_800B2194_collisionPos;
        dx = p->unk0 - box->unk0;
        dz = p->unk8 - box->unk4;
        side = ((dx * box->unkA / box->unk6 < dz) << 1) | (dx * -box->unkA / box->unk6 < dz);
        if (side == 0 || side == 3) {
            out[2] = box->unk4 - p->unk8;
            out[2] = (p->unk8 < box->unk4) ? out[2] - d : out[2] + d;
        } else if (side == 1 || side == 2) {
            out[0] = box->unk0 - D_800B2194_collisionPos->unk0;
            out[0] = (D_800B2194_collisionPos->unk0 < box->unk0) ? out[0] - w : out[0] + w;
        }
        if ((u32)((flags & 0xFF) - 0x40) < 4) {
            if (D_800B2194_collisionPos->unk4 - query->unk8 < top[0] && top[0] - top[1] < D_800B2194_collisionPos->unk4) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, box) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, box)) {
                    out[3] = top[0] - (D_800B2194_collisionPos->unk4 - query->unk8);
                }
            }
        } else {
            if (D_800B2194_collisionPos->unk4 - query->unk8 < top[0] && top[0] - top[1] < D_800B2194_collisionPos->unk4 - query->unk8 && top[0] < D_800B2194_collisionPos->unk4) {
                if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, box) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, box)) {
                    out[3] = top[0] - (D_800B2194_collisionPos->unk4 - query->unk8);
                }
            }
        }
        if ((u32)((flags & 0xFF) - 7) < 4) {
            a = top[0];
        } else {
            a = top[0] - top[1];
        }
        if (D_800B2194_collisionPos->unk4 - 0x60 < a) {
            if ((u32)((flags & 0xFF) - 0x40) < 4) {
                return 0;
            }
            if ((flags & 0xF00) == 0x800) {
                if (side == 3) return 0;
            } else if ((flags & 0xF00) == 0xC00) {
                if (side == 2) return 0;
            } else if ((flags & 0xF00) == 0x400) {
                if (side == 1) return 0;
            } else if (side == 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
