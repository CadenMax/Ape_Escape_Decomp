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

s32 Ground_ShapeSlopeBox_8004F020(s16 shape, Box *size, Pos *pos, s32 *out) {
    s16 h;

    if (pos->unk0 < -size->unk0 || size->unk0 < pos->unk0 ||
        pos->unk8 < -size->unk4 || size->unk4 < pos->unk8) {
        return 0;
    }
    *out = 0;
    if (size->unk0 < 0x41 || size->unk4 < 0x41) {
        *out = size->unk2;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = 0;
        return 1;
    }
    switch (shape) {
    case 0x55:
        h = size->unk2 / 2;
        *out = h + h * pos->unk8 / size->unk4;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = (-size->unk2 << 9) / (size->unk4 * 2);
        break;
    case 0x57:
        h = size->unk2 / 2;
        *out = h - h * pos->unk8 / size->unk4;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = (size->unk2 << 9) / (size->unk4 * 2);
        break;
    case 0x58:
        h = size->unk2 / 2;
        *out = h + h * pos->unk0 / size->unk0;
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = (-size->unk2 << 9) / (size->unk0 * 2);
        break;
    case 0x56:
        h = size->unk2 / 2;
        *out = h - h * pos->unk0 / size->unk0;
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = (size->unk2 << 9) / (size->unk0 * 2);
        break;
    }
    return 1;
}
