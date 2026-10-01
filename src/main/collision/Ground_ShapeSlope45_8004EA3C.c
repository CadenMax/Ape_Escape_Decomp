#include "ctx.h"

typedef struct Box {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Box;

typedef struct Pos {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Pos;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeSlope45_8004EA3C(s16 shape, Box *size, Pos *pos, s32 *out) {
    s32 old;
    s32 t;

    old = *out;
    *out = 0;
    if (pos->unk0 < -size->unk0 || size->unk0 < pos->unk0 ||
        pos->unk8 < -size->unk4 || size->unk4 < pos->unk8) {
        return 0;
    }
    switch (shape) {
    case 7:
        *out = pos->unk8 + 0x100;
        D_800AF3D0_groundSlopeZ = -0x200;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 9:
        *out = -pos->unk8 + 0x100;
        D_800AF3D0_groundSlopeZ = 0x200;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 10:
        *out = pos->unk0 + 0x100;
        D_800AF3CC_groundSlopeX = -0x200;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 8:
        *out = -pos->unk0 + 0x100;
        D_800AF3CC_groundSlopeX = 0x200;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 64:
        if (pos->unk4 < old - (pos->unk8 + 0x100)) {
            *out = size->unk2;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            out[1] = pos->unk8 + 0x100;
            return 1;
        }
        return 0;
    case 66:
        if (pos->unk4 < old - (0x100 - pos->unk8)) {
            *out = size->unk2;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            out[1] = -pos->unk8 + 0x100;
            return 1;
        }
        return 0;
    case 67:
        if (pos->unk4 < old - (pos->unk0 + 0x100)) {
            *out = size->unk2;
            t = pos->unk0;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            t += 0x100;
            out[1] = t;
            return 1;
        }
        return 0;
    case 65:
        if (pos->unk4 < old - (0x100 - pos->unk0)) {
            *out = size->unk2;
            t = -pos->unk0;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            t += 0x100;
            out[1] = t;
            return 1;
        }
        return 0;
    }
    return 1;
}
