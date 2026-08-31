#include "ctx.h"

typedef struct UnkE53E0 {
    u8 unk000[0x158];
    u32 unk158;
    u32 unk15C;
    u32 unk160;
} UnkE53E0;

extern UnkE53E0 D_800E53E0;
extern u16 D_80136E30;

s32 func_80136724(void) {
    u16 temp;

    if (D_800E53E0.unk158 & D_800E53E0.unk160 & 0x800) {
        return -1;
    }
    temp = D_80136E30 + 1;
    D_80136E30 = temp;
    if ((s16) temp >= 0x259) {
        return -1;
    }
    return 0;
}
