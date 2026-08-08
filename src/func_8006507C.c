#include "ctx.h"

typedef struct Unk800E53E0 {
    u8 unk0[40][4];
    u8 pad_A0[4];
    u16 unkA4[40];
    u8 pad_F4[0x7C];
    u32 unk170;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;

s32 func_8006507C(void) {
    s32 i;
    s32 t;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        t = i - 40;
        if (D_800E53E0.unkA4[(D_800E53E0.unk170 - t) % 40] == 8) {
            return 1;
        }
    }
    return 0;
}
