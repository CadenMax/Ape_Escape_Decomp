#include "ctx.h"

typedef struct Struct8004FFE8_A {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct8004FFE8_A;

typedef struct Struct8004FFE8_B {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct8004FFE8_B;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;
extern s32 func_800303E0(s32 arg0);
extern int abs(int);

s32 Ground_ShapeHalfCylinder_8004FFE8(s16 shape, Struct8004FFE8_A *box, Struct8004FFE8_B *pos, s32 *height) {
    s32 dz;
    s32 dx;
    s32 rz;
    s32 rx;
    s32 h;

    *height = 0;
    dz = pos->unk8;
    rz = box->unk4;
    if (rz < abs(dz)) {
        goto fail;
    }
    dx = pos->unk0;
    rx = box->unk0;
    if (rx < abs(dx)) {
        goto fail;
    }
    if (shape == 0x24) {
        h = func_800303E0((rz * rz) - (dz * dz));
        if (h < pos->unk4) {
            goto fail;
        }
        *height = h;
        D_800AF3CC_groundSlopeX = 0;
    } else {
        h = func_800303E0((rx * rx) - (dx * dx));
        if (h < pos->unk4) {
        fail:
            return 0;
        }
        *height = h;
        D_800AF3D0_groundSlopeZ = 0;
    }
    return 1;
}
