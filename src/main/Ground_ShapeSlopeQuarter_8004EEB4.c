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

s32 Ground_ShapeSlopeQuarter_8004EEB4(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    *arg3 = 0;
    if (arg2->unk0 < -arg1->unk0 || arg1->unk0 < arg2->unk0 ||
        arg2->unk8 < -arg1->unk4 || arg1->unk4 < arg2->unk8) {
        return 0;
    }
    switch (arg0) {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        *arg3 = arg2->unk8 / 4 - 0x940 + (arg0 << 7);
        D_800AF3D0_groundSlopeZ = -0x80;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        *arg3 = (arg0 << 7) - (arg2->unk8 / 4 + 0xD40);
        D_800AF3D0_groundSlopeZ = 0x80;
        D_800AF3CC_groundSlopeX = 0;
        break;
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        *arg3 = arg2->unk0 / 4 - 0xF40 + (arg0 << 7);
        D_800AF3CC_groundSlopeX = -0x80;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
        *arg3 = (arg0 << 7) - (arg2->unk0 / 4 + 0xB40);
        D_800AF3CC_groundSlopeX = 0x80;
        D_800AF3D0_groundSlopeZ = 0;
        break;
    }
    return 1;
}
