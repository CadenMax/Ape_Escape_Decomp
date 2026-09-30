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
s32 Ground_LyingTubeHeight_800500F8(s16 shape, Box *box, Pos *pos, s32 *height) {
    s32 d;
    s32 r;
    s32 t;

    *height = 0;
    if (shape == 0x53) {
        if (abs(pos->z) > box->unk4 + 0x100) {
            return 0;
        }
        if (abs(pos->x) > box->unk0) {
            return 0;
        }
        d = Vec_Length_80046638(pos->y, 0, pos->z);
        if (pos->y < 0) {
            r = box->unk4;
            if (r - 0x100 < d) {
                *height = func_800303E0((r + 0x100) * (r + 0x100) - pos->z * pos->z);
            } else {
                *height = -func_800303E0((r - 0x100) * (r - 0x100) - pos->z * pos->z);
            }
        } else {
            r = box->unk4;
            if (r + 0x100 < d) {
                *height = 0;
            } else if (d < r - 0xC0) {
                *height = -func_800303E0((r - 0x100) * (r - 0x100) - pos->z * pos->z);
            } else {
                *height = -func_800303E0((r + 0x100) * (r + 0x100) - pos->z * pos->z);
            }
        }
        D_800AF3CC_groundSlopeX = 0;
        if (*height < 0) {
            D_800AF3D0_groundSlopeZ = ((-(abs(*height) + 0x100) + box->unk4) * 3072) / (box->unk4 - 0x100);
            if (pos->z > 0) {
                D_800AF3D0_groundSlopeZ = -D_800AF3D0_groundSlopeZ;
            }
            if (abs(D_800AF3D0_groundSlopeZ) < 0x80) {
                D_800AF3D0_groundSlopeZ = 0;
            }
        } else {
            D_800AF3D0_groundSlopeZ = 0;
        }
    } else {
        if (abs(pos->x) > box->unk0 + 0x100) {
            return 0;
        }
        if (abs(pos->z) > box->unk4) {
            return 0;
        }
        d = Vec_Length_80046638(pos->y, 0, pos->x);
        if (pos->y < 0) {
            r = box->unk0;
            if (r - 0x100 < d) {
                *height = func_800303E0((r + 0x100) * (r + 0x100) - pos->x * pos->x);
            } else {
                *height = -func_800303E0((r - 0x100) * (r - 0x100) - pos->x * pos->x);
            }
        } else {
            r = box->unk0;
            if (r + 0x100 < d) {
                *height = 0;
            } else if (d < r - 0xC0) {
                *height = -func_800303E0((r - 0x100) * (r - 0x100) - pos->x * pos->x);
            } else {
                *height = -func_800303E0((r + 0x100) * (r + 0x100) - pos->x * pos->x);
            }
        }
        D_800AF3D0_groundSlopeZ = 0;
        if (*height < 0) {
            D_800AF3CC_groundSlopeX = ((-(abs(*height) + 0x100) + box->unk0) * 3072) / (box->unk0 - 0x100);
            if (*(s32 *)pos > 0) {
                D_800AF3CC_groundSlopeX = -D_800AF3CC_groundSlopeX;
            }
            if (abs(D_800AF3CC_groundSlopeX) < 0x80) {
                D_800AF3CC_groundSlopeX = 0;
            }
        } else {
            D_800AF3CC_groundSlopeX = 0;
        }
    }
    return *height != 0;
}
