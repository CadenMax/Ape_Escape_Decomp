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
extern s32 Collision_OverlapsHeight_800504B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Collision_InsideBoxXZ_80073BC4(StructB *arg0, StructA *arg1);

s32 Collision_ShapeBox_80073C28(StructA *box, StructD *query, s32 *out) {
    s16 w;
    s16 d;
    s32 dx;
    s32 dz;
    s16 side;

    switch (query->unk4) {
    case 0x3C:
        box->unk4 -= box->unkA;
        break;
    case 0x3D:
        box->unk0 -= box->unk6;
        break;
    case 0x3E:
        box->unk4 += box->unkA;
        break;
    case 0x3F:
        box->unk0 += box->unk6;
        break;
    }
    if (box->unk6 == 0) {
        box->unk6 = 1;
    }
    w = box->unk6 + query->unk0;
    d = box->unkA + query->unk0;
    if (box->unk0 + w < D_800B2194_collisionPos->unk0 || D_800B2194_collisionPos->unk0 < box->unk0 - w
        || box->unk4 + d < D_800B2194_collisionPos->unk8 || D_800B2194_collisionPos->unk8 < box->unk4 - d) {
        return 0;
    }
    if (Collision_OverlapsHeight_800504B0(D_800B2194_collisionPos->unk4, query->unk8, box->unk2, box->unk8) != 0) {
        dx = D_800B2194_collisionPos->unk0 - box->unk0;
        dz = D_800B2194_collisionPos->unk8 - box->unk4;
        if (ABS(dx) > box->unk6 && ABS(dz) > box->unkA) {
            dx = (dx > box->unk6) ? dx - box->unk6 : dx + box->unk6;
            dz = (dz > box->unkA) ? dz - box->unkA : dz + box->unkA;
            side = ((dx < dz) << 1) | (-dx < dz);
        } else {
            side = ((dx * box->unkA / box->unk6 < dz) << 1) | (dx * -box->unkA / box->unk6 < dz);
        }
        if (side == 0 || side == 3) {
            out[2] = box->unk4 - D_800B2194_collisionPos->unk8;
            out[2] = (D_800B2194_collisionPos->unk8 < box->unk4) ? out[2] - d : out[2] + d;
        } else if (side == 1 || side == 2) {
            out[0] = box->unk0 - D_800B2194_collisionPos->unk0;
            out[0] = (D_800B2194_collisionPos->unk0 < box->unk0) ? out[0] - w : out[0] + w;
        }
        if (D_800B2194_collisionPos->unk4 - query->unk8 < box->unk2 && box->unk2 - box->unk8 < D_800B2194_collisionPos->unk4) {
            if (Collision_InsideBoxXZ_80073BC4(D_800B2194_collisionPos, box) && Collision_InsideBoxXZ_80073BC4(D_800B2198_collisionPrev, box)) {
                out[3] = box->unk2 - (D_800B2194_collisionPos->unk4 - query->unk8);
            }
        }
        return 1;
    }
    return 0;
}
