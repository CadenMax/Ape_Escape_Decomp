#include "ctx.h"

typedef struct Unk800E53E0 {
    u8 unk0[40][4];
    u8 pad_A0[4];
    u16 unkA4[40];
    u8 pad_F4[0x7C];
    s32 unk170;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;

s32 func_80064B84(void) {
    s32 i;
    s32 t;
    s32 index;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }
    index = D_800E53E0.unk170;
    for (i = 0; i < 10; i++) {
        t = i - 40;
        if (D_800E53E0.unkA4[(index - t) % 40] == 2) {
            return 1;
        }
    }
    return 0;
}
