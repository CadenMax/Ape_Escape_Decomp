#include "ctx.h"
#include "zako.h"

// ZakoAI types 0x05/0x21/0x31: accelerate unkA8 by 10 (+10*unk8F once positive), cap 0x190
void ZakoAI_Type05_21_31_Accelerate_80053A8C(Zako *z) {
    s16 speed;

    speed = (u16)z->unkA8 + 0xA;
    z->unkA8 = speed;

    if (speed > 0) {
        z->unkA8 = speed + z->unk8F * 0xA;
    }

    if (z->unkA8 >= 0x191) {
        z->unkA8 = 0x190;
    }
}
