#include "ctx.h"

typedef struct Struct800E53E0 {
    s8 unk0[0x170];
    s32 unk170;
} Struct800E53E0;

extern Struct800E53E0 D_800E53E0;

s32 func_800140D8(s32 arg0) {
    s8 *p;
    s8 temp0;
    s8 temp1;

    p = (s8 *) &D_800E53E0 + (D_800E53E0.unk170 * 4);
    temp0 = p[2];
    if (temp0 >= 0x61) {
        arg0 |= 0x2000;
    }
    if (temp0 < -0x60) {
        arg0 |= 0x8000;
    }
    temp1 = p[3];
    if (temp1 >= 0x61) {
        arg0 |= 0x1000;
    }
    if (temp1 < -0x60) {
        arg0 |= 0x4000;
    }
    return arg0;
}
