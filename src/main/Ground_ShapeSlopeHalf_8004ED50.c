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

s32 Ground_ShapeSlopeHalf_8004ED50(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {

    if (arg2->unk0 < -arg1->unk0 || arg1->unk0 < arg2->unk0 ||
        arg2->unk8 < -arg1->unk4 || arg1->unk4 < arg2->unk8) {
        return 0;
    }
    *arg3 = 0;
    switch (arg0) {
    case 0xB:
    case 0xC:
        *arg3 = arg2->unk8 / 2 - 0xA80 + (arg0 << 8);
        D_800AF3D0_groundSlopeZ = -0x100;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0xF:
    case 0x10:
        *arg3 = (arg0 << 8) - (arg2->unk8 / 2 + 0xE80);
        D_800AF3D0_groundSlopeZ = 0x100;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x11:
    case 0x12:
        *arg3 = arg2->unk0 / 2 - 0x1080 + (arg0 << 8);
        D_800AF3CC_groundSlopeX = -0x100;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 0xD:
    case 0xE:
        *arg3 = (arg0 << 8) - (arg2->unk0 / 2 + 0xC80);
        D_800AF3CC_groundSlopeX = 0x100;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    }
    return 1;
}
