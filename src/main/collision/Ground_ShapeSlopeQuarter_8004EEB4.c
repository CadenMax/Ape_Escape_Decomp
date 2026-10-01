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

s32 Ground_ShapeSlopeQuarter_8004EEB4(s16 shape, Box *size, Pos *pos, s32 *out) {
    *out = 0;
    if (pos->unk0 < -size->unk0 || size->unk0 < pos->unk0 ||
        pos->unk8 < -size->unk4 || size->unk4 < pos->unk8) {
        return 0;
    }
    switch (shape) {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        *out = pos->unk8 / 4 - 0x940 + (shape << 7);
        D_800AF3D0_groundSlopeZ = -0x80;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        *out = (shape << 7) - (pos->unk8 / 4 + 0xD40);
        D_800AF3D0_groundSlopeZ = 0x80;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        *out = pos->unk0 / 4 - 0xF40 + (shape << 7);
        D_800AF3CC_groundSlopeX = -0x80;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
        *out = (shape << 7) - (pos->unk0 / 4 + 0xB40);
        D_800AF3CC_groundSlopeX = 0x80;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    }
    return 1;
}
