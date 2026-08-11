#include "ctx.h"

typedef struct Struct800584E8 {
    u8 pad0[0x8C];
    u16 unk8C;
    u8 unk8E;
    u8 pad8F[0x51];
    u32 unkE0;
} Struct800584E8;

void func_800584E8(Struct800584E8 *arg0, s8 arg1) {
    u32 temp_v1;
    u8 temp_v0;

    if (arg1 == 0) {
        if ((arg0->unkE0 >> 6) & 1) {
            arg0->unk8E = ((arg0->unk8E + arg0->unk8C) - 1) % (s32) arg0->unk8C;
        } else {
            arg0->unk8E = (arg0->unk8E + 1) % (s32) arg0->unk8C;
        }
        return;
    }
    temp_v1 = arg0->unkE0;
    if ((temp_v1 >> 6) & 1) {
        temp_v0 = arg0->unk8E;
        if (temp_v0 == 0) {
            arg0->unkE0 = temp_v1 & ~0x40;
            arg0->unk8E = 1;
            return;
        }
        arg0->unk8E = temp_v0 - 1;
        return;
    }
    arg0->unk8E++;
    if (arg0->unk8E == arg0->unk8C) {
        arg0->unkE0 |= 0x40;
        arg0->unk8E = (u8) arg0->unk8C - 2;
    }
}
