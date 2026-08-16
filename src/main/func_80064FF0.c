#include "ctx.h"

typedef struct {
    u8 unk0[40][4];
    u8 unkA0[4];
    u16 unkA4[40];
    u8 unkF4[0x7C];
    s32 unk170;
} Unk800E53E0;

extern Unk800E53E0 D_800E53E0;

s32 func_80064FF0(void) {
    s32 i;
    s32 j;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        j = i - 40;
        if (D_800E53E0.unkA4[(u32)(D_800E53E0.unk170 - j) % 40] == 4) {
            return 1;
        }
    }
    return 0;
}
