#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct10;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct6;

extern Struct10 D_800A4ED0;
extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;
extern s32 Collision_DiagonalDistance_80077518(s32, VECTOR *, SVECTOR *, void *);

// D_800AF260_groundShapes shapes 0x26-0x29: inside the box and func_80077518(shape | D_800A4ED0[shape - 0x26]) <= 0 -> height box[1], slope 0 (probably a diagonal half-tile)
s32 Ground_ShapeDiagonalHalf_8004F350(s16 arg0, Struct6 *arg1, VECTOR *arg2, s32 *arg3) {
    Struct10 sp10;
    u8 sp20[16];
    SVECTOR sp30;
    u8 *p;

    sp10 = D_800A4ED0;
    p = (u8 *)&sp10;
    *arg3 = 0;
    if (arg2->vx < -arg1->unk0) {
        return 0;
    }
    if (arg2->vx > arg1->unk0) {
        return 0;
    }
    if (arg2->vz < -arg1->unk4) {
        return 0;
    }
    if (arg2->vz > arg1->unk4) {
        return 0;
    }
    sp30.vz = 0;
    sp30.vy = 0;
    sp30.vx = 0;
    if (Collision_DiagonalDistance_80077518(arg0 | *(s32 *)(p + ((arg0 - 0x26) << 2)), arg2, &sp30, sp20) > 0) {
        return 0;
    }
    D_800AF3CC_groundSlopeX = 0;
    D_800AF3D0_groundSlopeZ = 0;
    *arg3 = arg1->unk2;
    return 1;
}
