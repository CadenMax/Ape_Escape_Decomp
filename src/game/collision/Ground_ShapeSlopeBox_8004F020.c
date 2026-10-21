#include "ctx.h"

typedef struct Box {
    s16 sizeX;                          // half-width
    s16 sizeY;                          // height (size[1])
    s16 sizeZ;                          // half-depth
} Box;

typedef struct Pos {
    s32 x;                              // x relative to the centre
    s32 y;                              // y
    s32 z;                              // z relative to the centre
} Pos;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeSlopeBox_8004F020(s16 shape, Box *size, Pos *pos, s32 *out) {
    s16 h;

    if (pos->x < -size->sizeX || size->sizeX < pos->x ||
        pos->z < -size->sizeZ || size->sizeZ < pos->z) {
        return 0;
    }

    *out = 0;

    if (size->sizeX < 0x41 || size->sizeZ < 0x41) {
        *out = size->sizeY;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = 0;
        return 1;
    }

    switch (shape) {
    case 0x55:
        h = size->sizeY / 2;
        *out = h + h * pos->z / size->sizeZ;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = (-size->sizeY << 9) / (size->sizeZ * 2);
        break;
    case 0x57:
        h = size->sizeY / 2;
        *out = h - h * pos->z / size->sizeZ;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = (size->sizeY << 9) / (size->sizeZ * 2);
        break;
    case 0x58:
        h = size->sizeY / 2;
        *out = h + h * pos->x / size->sizeX;
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = (-size->sizeY << 9) / (size->sizeX * 2);
        break;
    case 0x56:
        h = size->sizeY / 2;
        *out = h - h * pos->x / size->sizeX;
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = (size->sizeY << 9) / (size->sizeX * 2);
        break;
    }

    return 1;
}
