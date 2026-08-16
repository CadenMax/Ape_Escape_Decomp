#include "ctx.h"

typedef struct Unk800E53E0 {
    u8 pad0[0xA4];
    u16 unkA4[40];
    u8 padF4[0x170 - 0xF4];
    s32 unk170;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;

s32 func_8006550C(void) {
    s32 i;
    s32 j;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        j = i - 40;
        if (D_800E53E0.unkA4[(u32)(D_800E53E0.unk170 - j) % 40] == 0x10) {
            return 1;
        }
    }
    return 0;
}
