#include "ctx.h"

typedef struct Struct800F51E0 {
    s8 unk00[0x28];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;
extern u16 D_800E555E;

void func_8007AA7C(void) {
    Struct800F51E0 *p;
    s16 var_v1;

    if (D_800E555E & 8) {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x190;
        p->unk2A = var_v1;
        var_v1 = -0x40;
    } else {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x320;
        p->unk2A = var_v1;
        var_v1 = -0x80;
    }
    p->unk28 = 0;
    p->unk2C = var_v1;
}
