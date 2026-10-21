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

s32 Ground_ShapeSlopeHalf_8004ED50(s16 shape, Box *size, Pos *pos, s32 *out) {

    if (pos->x < -size->sizeX || size->sizeX < pos->x ||
        pos->z < -size->sizeZ || size->sizeZ < pos->z) {
        return 0;
    }

    *out = 0;

    switch (shape) {
    case 0xB:
    case 0xC:
        *out = pos->z / 2 - 0xA80 + (shape << 8);
        D_800AF3D0_groundSlopeZ = -0x100;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0xF:
    case 0x10:
        *out = (shape << 8) - (pos->z / 2 + 0xE80);
        D_800AF3D0_groundSlopeZ = 0x100;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x11:
    case 0x12:
        *out = pos->x / 2 - 0x1080 + (shape << 8);
        D_800AF3CC_groundSlopeX = -0x100;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 0xD:
    case 0xE:
        *out = (shape << 8) - (pos->x / 2 + 0xC80);
        D_800AF3CC_groundSlopeX = 0x100;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    }

    return 1;
}
