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

s32 Ground_ShapeFlat_8004E35C(s16 shape, Box *box, Pos *pos, s32 *height) {
    s16 x;
    s16 y;

    *height = 0;
    switch (shape) {
    case 0x3C:
        x = 0;
        y = -box->unk4;
        break;
    case 0x3D:
        x = -box->unk0;
        y = 0;
        break;
    case 0x3E:
        x = 0;
        y = box->unk4;
        break;
    case 0x3F:
        x = box->unk0;
        y = 0;
        break;
    default:
        x = 0;
        y = 0;
        break;
    }

    if ((pos->unk0 < x - box->unk0) || (x + box->unk0 < pos->unk0) ||
        (pos->unk8 < y - box->unk4) || (y + box->unk4 < pos->unk8) ||
        (box->unk0 == 0) || (box->unk4 == 0)) {
        return 0;
    }
    *height = box->unk2;
    D_800AF3D0_groundSlopeZ = 0;
    D_800AF3CC_groundSlopeX = 0;
    return 1;
}
