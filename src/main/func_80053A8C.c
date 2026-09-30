#include "ctx.h"
#include "zako.h"

void func_80053A8C(Zako *arg0) {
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
