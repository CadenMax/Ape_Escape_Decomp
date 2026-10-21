#include "ctx.h"

typedef struct Box {
    s16 sizeX;                          // half-width
    s16 sizeY;                          // height (the flat top)
    s16 sizeZ;                          // half-depth
} Box;

typedef struct Pos {
    s32 x;                              // x relative to the centre
    s32 y;                              // y
    s32 z;                              // z relative to the centre
} Pos;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeFlat_8004E35C(s16 shape, Box *box, Pos *pos, s32 *height) {
    s16 x;
    s16 y;

    *height = 0;

    switch (shape) {
    case 0x3C:
        x = 0;
        y = -box->sizeZ;
        break;
    case 0x3D:
        x = -box->sizeX;
        y = 0;
        break;
    case 0x3E:
        x = 0;
        y = box->sizeZ;
        break;
    case 0x3F:
        x = box->sizeX;
        y = 0;
        break;
    default:
        x = 0;
        y = 0;
        break;
    }

    if ((pos->x < x - box->sizeX) || (x + box->sizeX < pos->x) ||
        (pos->z < y - box->sizeZ) || (y + box->sizeZ < pos->z) ||
        (box->sizeX == 0) || (box->sizeZ == 0)) {
        return 0;
    }

    *height = box->sizeY;
    D_800AF3D0_groundSlopeZ = 0;
    D_800AF3CC_groundSlopeX = 0;
    return 1;
}
