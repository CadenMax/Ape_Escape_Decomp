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

s32 Ground_ShapeSlopeBox_8004F020(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    s16 h;

    if (arg2->unk0 < -arg1->unk0 || arg1->unk0 < arg2->unk0 ||
        arg2->unk8 < -arg1->unk4 || arg1->unk4 < arg2->unk8) {
        return 0;
    }
    *arg3 = 0;
    if (arg1->unk0 < 0x41 || arg1->unk4 < 0x41) {
        *arg3 = arg1->unk2;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = 0;
        return 1;
    }
    switch (arg0) {
    case 0x55:
        h = arg1->unk2 / 2;
        *arg3 = h + h * arg2->unk8 / arg1->unk4;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = (-arg1->unk2 << 9) / (arg1->unk4 * 2);
        break;
    case 0x57:
        h = arg1->unk2 / 2;
        *arg3 = h - h * arg2->unk8 / arg1->unk4;
        D_800AF3CC_groundSlopeX = 0;
        D_800AF3D0_groundSlopeZ = (arg1->unk2 << 9) / (arg1->unk4 * 2);
        break;
    case 0x58:
        h = arg1->unk2 / 2;
        *arg3 = h + h * arg2->unk0 / arg1->unk0;
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = (-arg1->unk2 << 9) / (arg1->unk0 * 2);
        break;
    case 0x56:
        h = arg1->unk2 / 2;
        *arg3 = h - h * arg2->unk0 / arg1->unk0;
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = (arg1->unk2 << 9) / (arg1->unk0 * 2);
        break;
    }
    return 1;
}
