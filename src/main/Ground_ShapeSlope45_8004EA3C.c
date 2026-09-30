#include "ctx.h"

typedef struct Box {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Box;

typedef struct Pos {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Pos;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeSlope45_8004EA3C(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    s32 old;
    s32 t;

    old = *arg3;
    *arg3 = 0;
    if (arg2->unk0 < -arg1->unk0 || arg1->unk0 < arg2->unk0 ||
        arg2->unk8 < -arg1->unk4 || arg1->unk4 < arg2->unk8) {
        return 0;
    }
    switch (arg0) {
    case 7:
        *arg3 = arg2->unk8 + 0x100;
        D_800AF3D0_groundSlopeZ = -0x200;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 9:
        *arg3 = -arg2->unk8 + 0x100;
        D_800AF3D0_groundSlopeZ = 0x200;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 10:
        *arg3 = arg2->unk0 + 0x100;
        D_800AF3CC_groundSlopeX = -0x200;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 8:
        *arg3 = -arg2->unk0 + 0x100;
        D_800AF3CC_groundSlopeX = 0x200;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 64:
        if (arg2->unk4 < old - (arg2->unk8 + 0x100)) {
            *arg3 = arg1->unk2;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            arg3[1] = arg2->unk8 + 0x100;
            return 1;
        }
        return 0;
    case 66:
        if (arg2->unk4 < old - (0x100 - arg2->unk8)) {
            *arg3 = arg1->unk2;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            arg3[1] = -arg2->unk8 + 0x100;
            return 1;
        }
        return 0;
    case 67:
        if (arg2->unk4 < old - (arg2->unk0 + 0x100)) {
            *arg3 = arg1->unk2;
            t = arg2->unk0;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            t += 0x100;
            arg3[1] = t;
            return 1;
        }
        return 0;
    case 65:
        if (arg2->unk4 < old - (0x100 - arg2->unk0)) {
            *arg3 = arg1->unk2;
            t = -arg2->unk0;
            D_800AF3CC_groundSlopeX = 0;
            D_800AF3D0_groundSlopeZ = 0;
            t += 0x100;
            arg3[1] = t;
            return 1;
        }
        return 0;
    }
    return 1;
}
