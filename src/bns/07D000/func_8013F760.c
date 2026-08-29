#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x4];
    s32 unk2C;
    u8 unk30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 unk66[0x42];
    u16 unkA8;
} Actor;

extern s32 func_80056DE4(Actor *, s32, s32, s16);
extern void func_8013EC78(Actor *, s32, s32, s32, s32);

s32 func_8013F760(Actor *arg0, s16 arg1) {
    s32 temp_a0;

    if (func_80056DE4(arg0, 0, 0, arg1) != 0) {
        return 1;
    }
    temp_a0 = (s32) (arg0->unkA8 << 0x10) >> 0x13;
    arg0->unk24 = arg0->unk24 + ((arg0->unk60 * temp_a0) >> 0xC);
    arg0->unk2C = arg0->unk2C + ((arg0->unk64 * temp_a0) >> 0xC);
    if (temp_a0 >= 0xB) {
        func_8013EC78(arg0, 0xB4, 0x32, 0, 5);
    }
    return 0;
}
