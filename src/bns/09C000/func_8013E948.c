#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xE0 - 0xA0];
    u32 unkE0;
} Actor;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);

void func_8013E948(Actor *arg0) {
    u16 temp;

    if ((Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0xA00) == 0) && ((arg0->unkE0 >> 2) & 1)) {
        arg0->unk80 = 1;
        arg0->unk7F = 0;
        temp = *arg0->unk88;
        arg0->unk24 = arg0->unk9A;
        arg0->unk28 = arg0->unk9C + 0x100;
        arg0->unk2C = arg0->unk9E;
        arg0->unk5C = temp;
    }
}
