#include "ctx.h"

typedef struct Unk800B4DC8 {
    s8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s8 pad30[0x48];
    u8 unk78;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern int abs(int);

s32 func_80040BFC(VECTOR *arg0, VECTOR *arg1) {
    s32 x0 = arg0->vx;
    s32 x1 = arg1->vx;
    s32 z0 = arg0->vz;
    s32 z1 = arg1->vz;
    s32 y0 = arg0->vy;
    s32 y1 = arg1->vy;
    s32 dx = x0 - x1;
    s32 dz = z0 - z1;

    if (((dx == 0) && (dz == 0)) || (D_800B4DC8_curMonkey->unk78 == 9)) {
        return D_800B4DC8_curMonkey->unk28;
    }
    if (abs(dx) < abs(dz)) {
        return y1 + (((y0 - y1) * (D_800B4DC8_curMonkey->unk2C - z1)) / dz);
    }
    return y1 + (((y0 - y1) * (D_800B4DC8_curMonkey->unk24 - x1)) / dx);
}
