#include "ctx.h"

typedef struct Box {
    s16 sizeX;                          // half-width
    s16 unk2;
    s16 sizeZ;                          // half-depth
} Box;

typedef struct Pos {
    s32 x;                              // x relative to the centre
    s32 unk4;
    s32 z;                              // z relative to the centre
} Pos;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeSlopeQuarter_8004EEB4(s16 shape, Box *size, Pos *pos, s32 *out) {
    *out = 0;

    if (pos->x < -size->sizeX || size->sizeX < pos->x ||
        pos->z < -size->sizeZ || size->sizeZ < pos->z) {
        return 0;
    }

    switch (shape) {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        *out = pos->z / 4 - 0x940 + (shape << 7);
        D_800AF3D0_groundSlopeZ = -0x80;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        *out = (shape << 7) - (pos->z / 4 + 0xD40);
        D_800AF3D0_groundSlopeZ = 0x80;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        *out = pos->x / 4 - 0xF40 + (shape << 7);
        D_800AF3CC_groundSlopeX = -0x80;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
        *out = (shape << 7) - (pos->x / 4 + 0xB40);
        D_800AF3CC_groundSlopeX = 0x80;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    }

    return 1;
}
