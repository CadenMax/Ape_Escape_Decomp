#include "ctx.h"

typedef struct Struct8004EC5C_A {
    s16 unk0;
    s16 unk2;
} Struct8004EC5C_A;

typedef struct Struct8004EC5C_B {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct8004EC5C_B;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 Ground_ShapeHalfCylinder_8004FFE8(s16 arg0, Struct8004EC5C_A *arg1, Struct8004EC5C_B *arg2, s32 *arg3);
extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

s32 Ground_ShapeRound_8004EC5C(s16 arg0, Struct8004EC5C_A *arg1, Struct8004EC5C_B *arg2, s32 *arg3) {
    s32 sp10;

    *arg3 = 0;
    if ((u32) ((u16) (arg0 - 0x46)) < 4U) {
        return 0;
    }
    if ((u32) ((u16) (arg0 - 0x24)) < 2U) {
        if (Ground_ShapeHalfCylinder_8004FFE8(arg0, arg1, arg2, &sp10) != 0) {
            *arg3 = sp10;
            return 1;
        }
        goto check;
    } else if ((u32) ((u16) (arg0 - 0x53)) >= 2U) {
        if (arg0 != 0x52) {
        check:
            if (Vec_Length_80046638(arg2->unk0, 0, arg2->unk8) < arg1->unk0) {
                D_800AF3D0_groundSlopeZ = 0;
                D_800AF3CC_groundSlopeX = 0;
                *arg3 = arg1->unk2;
                return 1;
            }
        }
    }
    return 0;
}
