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

s32 Ground_ShapeFlat_8004E35C(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    s16 x;
    s16 y;

    *arg3 = 0;
    switch (arg0) {
    case 0x3C:
        x = 0;
        y = -arg1->unk4;
        break;
    case 0x3D:
        x = -arg1->unk0;
        y = 0;
        break;
    case 0x3E:
        x = 0;
        y = arg1->unk4;
        break;
    case 0x3F:
        x = arg1->unk0;
        y = 0;
        break;
    default:
        x = 0;
        y = 0;
        break;
    }

    if ((arg2->unk0 < x - arg1->unk0) || (x + arg1->unk0 < arg2->unk0) ||
        (arg2->unk8 < y - arg1->unk4) || (y + arg1->unk4 < arg2->unk8) ||
        (arg1->unk0 == 0) || (arg1->unk4 == 0)) {
        return 0;
    }
    *arg3 = arg1->unk2;
    D_800AF3D0_groundSlopeZ = 0;
    D_800AF3CC_groundSlopeX = 0;
    return 1;
}
