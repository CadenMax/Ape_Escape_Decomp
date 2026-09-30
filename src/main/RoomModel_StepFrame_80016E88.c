#include "ctx.h"

typedef struct S16E88_inner {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
} S16E88_inner;

typedef struct S16E88 {
    S16E88_inner *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u16 unk18;
    u16 unk1A;
} S16E88;

void RoomModel_StepFrame_80016E88(S16E88 *arg0) {
    S16E88_inner *inner;
    u16 *ptr;
    u16 temp_a3;
    u16 temp_a2;
    u32 var_a1;

    inner = arg0->unk0;
    temp_a3 = arg0->unk18;
    temp_a2 = arg0->unk1A;
    ptr = (u16 *)((u8 *)inner + inner->unkC * 4);
    var_a1 = temp_a3 + 1;
    if (!(temp_a2 & 1)) {
        if (*ptr < var_a1) {
            var_a1 = 1;
            if (temp_a2 & 2) {
                var_a1 = temp_a3;
            }
        }
        arg0->unk18 = var_a1;
    }
}
