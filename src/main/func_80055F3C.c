#include "ctx.h"

typedef struct Unk80055F3C {
    char pad0[0xA6];
    s16 unkA6;
    char padA8[2];
    s16 unkAA;
    char padAC[0x33];
    s8 unkDF;
    u32 unkE0_lo : 19;
    u32 unkE0_b19 : 1;
    u32 unkE0_hi : 12;
} Unk80055F3C;

extern u16 D_800AE9D0;

void func_80055F3C(Unk80055F3C *arg0, s32 arg1) {
    s32 temp;
    u16 t;

    t = D_800AE9D0 * 5 + 1;
    D_800AE9D0 = t;
    temp = (s32)((t >> 8) << 12) / 255;
    arg0->unkAA = temp % 0x1000;
    t = D_800AE9D0 * 5 + 1;
    D_800AE9D0 = t;
    arg0->unkE0_b19 = t >> 8;
    arg0->unkDF = (arg1 * 3960) / (arg0->unkA6 * 10);
}
