#include "ctx.h"

typedef struct Struct800E08B0 {
    u8 unk0[0x1A];
    u16 unk1A;
    u8 unk1C[0x4A];
} Struct800E08B0;

typedef struct Struct800F7680 {
    u8 unk0[3];
    s8 unk3;
} Struct800F7680;

extern Struct800E08B0 D_800E08B0[];
extern Struct800F7680 D_800F7680;

s16 func_800A206C(s16 arg0) {
    Struct800F7680 *p;
    u16 i;
    u16 count;

    p = &D_800F7680;
    count = 0;
    if (arg0 < 0x19) {
        for (i = 0; i < 0x18; i++) {
            if (D_800E08B0[i].unk1A != 0) {
                count++;
            }
        }
        if (count > arg0) {
            arg0 = -1;
        } else {
            p->unk3 = arg0;
            arg0 = 0;
        }
    } else {
        arg0 = -1;
    }
    return arg0;
}
