#include "ctx.h"

typedef struct {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
    char pad8C[0xA0 - 0x8C];
    u16 unkA0;
    char padA2[0xB0 - 0xA2];
    u16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} S_80055348;

void func_80055348(S_80055348 *arg0) {
    u16 val;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk7F = 0;
        val = *arg0->unk88;
        arg0->unkE0 |= 8;
        arg0->unk5C = val;
    }
}
