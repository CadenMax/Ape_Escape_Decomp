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

s32 Ground_ShapeHalfCylinder_8004FFE8(s16 arg0, Struct8004FFE8_A *arg1, Struct8004FFE8_B *arg2, s32 *arg3) {
    s32 dz;
    s32 dx;
    s32 rz;
    s32 rx;
    s32 res;

    *arg3 = 0;
    dz = arg2->unk8;
    rz = arg1->unk4;
    if (rz < abs(dz)) {
        goto fail;
    }
    dx = arg2->unk0;
    rx = arg1->unk0;
    if (rx < abs(dx)) {
        goto fail;
    }
    if (arg0 == 0x24) {
        res = func_800303E0((rz * rz) - (dz * dz));
        if (res < arg2->unk4) {
            goto fail;
        }
        *arg3 = res;
        D_800AF3CC_groundSlopeX = 0;
    } else {
        res = func_800303E0((rx * rx) - (dx * dx));
        if (res < arg2->unk4) {
        fail:
            return 0;
        }
        *arg3 = res;
        D_800AF3D0_groundSlopeZ = 0;
    }
    return 1;
}
