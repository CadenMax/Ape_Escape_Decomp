#include "ctx.h"

typedef struct Actor2 {
    char pad0[0x5C];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x7F - 0x66];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    u16 *unk88;
} Actor2;

extern void func_80057524(Actor2 *, s32, s32, s32, s32);
extern void func_801413AC(Actor2 *, s32);

void func_801413F8(Actor2 *arg0) {
    s16 temp_a0;
    s16 temp_v1;
    s32 temp_s4;
    s32 temp_s3;
    s32 temp_s2;
    s32 temp_s1;
    u16 base;
    u16 state;

    temp_a0 = arg0->unk60;
    temp_v1 = arg0->unk64;
    temp_s4 = (temp_a0 * 0x7D) >> 0xC;
    temp_s3 = (temp_v1 * 0x7D) >> 0xC;
    temp_s2 = ((-temp_v1) * 0x19) >> 0xC;
    temp_s1 = (temp_a0 * 0x19) >> 0xC;
    base = arg0->unk88[arg0->unk7F * 2];
    state = arg0->unk5C;
    if ((state != base + 0xA) && (state != base + 0x11)) {
        return;
    }
    func_80057524(arg0, 4, temp_s4 + temp_s2, 0x64, temp_s3 + temp_s1);
    func_80057524(arg0, 4, temp_s4 - temp_s2, 0x64, temp_s3 - temp_s1);
    func_801413AC(arg0, 0xBA);
}
