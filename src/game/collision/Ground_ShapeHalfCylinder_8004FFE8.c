#include "ctx.h"

typedef struct Struct8004FFE8_A {
    s16 sizeX;                          // half-width
    s16 unk2;
    s16 sizeZ;                          // half-depth
} Struct8004FFE8_A;

typedef struct Struct8004FFE8_B {
    s32 x;                              // x relative to the centre
    s32 y;                              // y
    s32 z;                              // z relative to the centre
} Struct8004FFE8_B;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;
extern s32 SquareRoot0(s32 arg0);
extern int abs(int);

s32 Ground_ShapeHalfCylinder_8004FFE8(s16 shape, Struct8004FFE8_A *box, Struct8004FFE8_B *pos, s32 *height) {
    s32 dz;
    s32 dx;
    s32 rz;
    s32 rx;
    s32 h;

    *height = 0;
    // every failure jumps to the one `return 0` inside the else; separate returns
    // lay the exits out differently -- the gotos are needed for the byte match
    dz = pos->z;
    rz = box->sizeZ;
    if (rz < abs(dz)) {
        goto fail;
    }

    dx = pos->x;
    rx = box->sizeX;
    if (rx < abs(dx)) {
        goto fail;
    }

    if (shape == 0x24) {
        h = SquareRoot0((rz * rz) - (dz * dz));
        if (h < pos->y) {
            goto fail;
        }

        *height = h;
        D_800AF3CC_groundSlopeX = 0;
    } else {
        h = SquareRoot0((rx * rx) - (dx * dx));
        if (h < pos->y) {
        fail:
            return 0;
        }

        *height = h;
        D_800AF3D0_groundSlopeZ = 0;
    }

    return 1;
}
