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

s32 Ground_ShapeSlope45_8004EA3C(s16 shape, Box *size, Pos *pos, s32 *out) {
    s32 old;
    s32 t;

    old = *out;
    *out = 0;

    if (pos->x < -size->sizeX || size->sizeX < pos->x ||
        pos->z < -size->sizeZ || size->sizeZ < pos->z) {
        return 0;
    }

    switch (shape) {
    case 7:
        *out = pos->z + 0x100;
        D_800AF3D0_groundSlopeZ = -0x200;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 9:
        *out = -pos->z + 0x100;
        D_800AF3D0_groundSlopeZ = 0x200;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 10:
        *out = pos->x + 0x100;
        D_800AF3CC_groundSlopeX = -0x200;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 8:
        *out = -pos->x + 0x100;
        D_800AF3CC_groundSlopeX = 0x200;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 64:
        if (pos->y < old - (pos->z + 0x100)) {
            *out = size->sizeY;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            out[1] = pos->z + 0x100;
            return 1;
        }

        return 0;
    case 66:
        if (pos->y < old - (0x100 - pos->z)) {
            *out = size->sizeY;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            out[1] = -pos->z + 0x100;
            return 1;
        }

        return 0;
    case 67:
        if (pos->y < old - (pos->x + 0x100)) {
            *out = size->sizeY;
            t = pos->x;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            t += 0x100;
            out[1] = t;
            return 1;
        }

        return 0;
    case 65:
        if (pos->y < old - (0x100 - pos->x)) {
            *out = size->sizeY;
            t = -pos->x;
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
