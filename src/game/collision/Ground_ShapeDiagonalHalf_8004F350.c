#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct10;

typedef struct {
    s16 sizeX;                          // half-width
    s16 sizeY;                          // height (size[1])
    s16 sizeZ;                          // half-depth
} Struct6;

extern Struct10 D_800A4ED0_diagonalOrients;
extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;
extern s32 Collision_DiagonalDistance_80077518(s32, VECTOR *, SVECTOR *, void *);

// D_800AF260_groundShapes shapes 0x26-0x29: inside the box and Collision_DiagonalDistance_80077518(shape | D_800A4ED0_diagonalOrients[shape - 0x26]) <= 0 -> height box[1], slope 0: the part of the box on one side of a diagonal
s32 Ground_ShapeDiagonalHalf_8004F350(s16 shape, Struct6 *box, VECTOR *pos, s32 *height) {
    Struct10 orients;
    u8 foot[16];
    SVECTOR origin;
    u8 *p;

    orients = D_800A4ED0_diagonalOrients;
    p = (u8 *)&orients;
    *height = 0;

    if (pos->vx < -box->sizeX) {
        return 0;
    }

    if (pos->vx > box->sizeX) {
        return 0;
    }

    if (pos->vz < -box->sizeZ) {
        return 0;
    }

    if (pos->vz > box->sizeZ) {
        return 0;
    }

    origin.vz = 0;
    origin.vy = 0;
    origin.vx = 0;

    if (Collision_DiagonalDistance_80077518(shape | *(s32 *)(p + ((shape - 0x26) << 2)), pos, &origin, foot) > 0) {
        return 0;
    }

    D_800AF3CC_groundSlopeX = 0;
    D_800AF3D0_groundSlopeZ = 0;
    *height = box->sizeY;
    return 1;
}
