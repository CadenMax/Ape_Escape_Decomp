#include "ctx.h"

typedef struct Struct8004EC5C_A {
    s16 sizeX;                          // radius (size[0]; Vec_Length < it)
    s16 sizeY;                          // height (the flat top)
} Struct8004EC5C_A;

typedef struct Struct8004EC5C_B {
    s32 x;                              // x relative to the centre
    s32 unk4;
    s32 z;                              // z relative to the centre
} Struct8004EC5C_B;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 Ground_ShapeHalfCylinder_8004FFE8(s16 arg0, Struct8004EC5C_A *arg1, Struct8004EC5C_B *arg2, s32 *arg3);
extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeRound_8004EC5C(s16 shape, Struct8004EC5C_A *size, Struct8004EC5C_B *pos, s32 *out) {
    s32 height;

    *out = 0;

    if ((u32) ((u16) (shape - 0x46)) < 4U) {
        return 0;
    }

    if ((u32) ((u16) (shape - 0x24)) < 2U) {
        if (Ground_ShapeHalfCylinder_8004FFE8(shape, size, pos, &height) != 0) {
            *out = height;
            return 1;
        }

        // jumps into the radius check below; written as early returns the 0x52 and 0x53/0x54
        // tests merge into one range test. Needed for the byte match
        goto check;
    } else if ((u32) ((u16) (shape - 0x53)) >= 2U) {
        if (shape != 0x52) {
        check:
            if (Vec_Length_80046638(pos->x, 0, pos->z) < size->sizeX) {
                D_800AF3D0_groundSlopeZ = 0;
                D_800AF3CC_groundSlopeX = 0;
                *out = size->sizeY;
                return 1;
            }
        }
    }

    return 0;
}
