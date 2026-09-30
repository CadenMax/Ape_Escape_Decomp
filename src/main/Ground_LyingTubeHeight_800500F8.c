#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Box;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos;

extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;

extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 func_800303E0(s32);
int abs(int);

// // Sub-shapes 0x53 (axis x) / 0x54 (axis z): height on a lying tube of radius size[0|2] with a 0x200-thick wall, +-sqrt((r+-0x100)^2 - d^2), and the slope in D_800AF3CC_groundSlopeX/D_800AF3D0_groundSlopeZ
s32 Ground_LyingTubeHeight_800500F8(s16 arg0, Box *arg1, Pos *arg2, s32 *arg3) {
    s32 d;
    s32 r;
    s32 t;

    *arg3 = 0;
    if (arg0 == 0x53) {
        if (abs(arg2->z) > arg1->unk4 + 0x100) {
            return 0;
        }
        if (abs(arg2->x) > arg1->unk0) {
            return 0;
        }
        d = Vec_Length_80046638(arg2->y, 0, arg2->z);
        if (arg2->y < 0) {
            r = arg1->unk4;
            if (r - 0x100 < d) {
                *arg3 = func_800303E0((r + 0x100) * (r + 0x100) - arg2->z * arg2->z);
            } else {
                *arg3 = -func_800303E0((r - 0x100) * (r - 0x100) - arg2->z * arg2->z);
            }
        } else {
            r = arg1->unk4;
            if (r + 0x100 < d) {
                *arg3 = 0;
            } else if (d < r - 0xC0) {
                *arg3 = -func_800303E0((r - 0x100) * (r - 0x100) - arg2->z * arg2->z);
            } else {
                *arg3 = -func_800303E0((r + 0x100) * (r + 0x100) - arg2->z * arg2->z);
            }
        }
        D_800AF3CC_groundSlopeX = 0;
        if (*arg3 < 0) {
            D_800AF3D0_groundSlopeZ = ((-(abs(*arg3) + 0x100) + arg1->unk4) * 3072) / (arg1->unk4 - 0x100);
            if (arg2->z > 0) {
                D_800AF3D0_groundSlopeZ = -D_800AF3D0_groundSlopeZ;
            }
            if (abs(D_800AF3D0_groundSlopeZ) < 0x80) {
                D_800AF3D0_groundSlopeZ = 0;
            }
        } else {
            D_800AF3D0_groundSlopeZ = 0;
        }
    } else {
        if (abs(arg2->x) > arg1->unk0 + 0x100) {
            return 0;
        }
        if (abs(arg2->z) > arg1->unk4) {
            return 0;
        }
        d = Vec_Length_80046638(arg2->y, 0, arg2->x);
        if (arg2->y < 0) {
            r = arg1->unk0;
            if (r - 0x100 < d) {
                *arg3 = func_800303E0((r + 0x100) * (r + 0x100) - arg2->x * arg2->x);
            } else {
                *arg3 = -func_800303E0((r - 0x100) * (r - 0x100) - arg2->x * arg2->x);
            }
        } else {
            r = arg1->unk0;
            if (r + 0x100 < d) {
                *arg3 = 0;
            } else if (d < r - 0xC0) {
                *arg3 = -func_800303E0((r - 0x100) * (r - 0x100) - arg2->x * arg2->x);
            } else {
                *arg3 = -func_800303E0((r + 0x100) * (r + 0x100) - arg2->x * arg2->x);
            }
        }
        D_800AF3D0_groundSlopeZ = 0;
        if (*arg3 < 0) {
            D_800AF3CC_groundSlopeX = ((-(abs(*arg3) + 0x100) + arg1->unk0) * 3072) / (arg1->unk0 - 0x100);
            if (*(s32 *)arg2 > 0) {
                D_800AF3CC_groundSlopeX = -D_800AF3CC_groundSlopeX;
            }
            if (abs(D_800AF3CC_groundSlopeX) < 0x80) {
                D_800AF3CC_groundSlopeX = 0;
            }
        } else {
            D_800AF3CC_groundSlopeX = 0;
        }
    }
    return *arg3 != 0;
}
