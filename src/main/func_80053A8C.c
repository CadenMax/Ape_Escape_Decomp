#include "ctx.h"

typedef struct {
    u8 pad[0x8F];
    u8 unk8F;
    u8 pad2[0x18];
    s16 unkA8;
} S_80053A8C;

void func_80053A8C(S_80053A8C *arg0) {
    s16 temp_a1;

    temp_a1 = (u16)arg0->unkA8 + 0xA;
    arg0->unkA8 = temp_a1;
    if (temp_a1 > 0) {
        arg0->unkA8 = temp_a1 + arg0->unk8F * 0xA;
    }
    if (arg0->unkA8 >= 0x191) {
        arg0->unkA8 = 0x190;
    }
}
