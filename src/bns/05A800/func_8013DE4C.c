#include "ctx.h"
#include "zako.h"

typedef struct Sub8013DE4C {
    u8 unk00[0x1C];
    u16 unk1C;
} Sub8013DE4C;

void func_8013DE4C(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 6) {
        arg0->state = 3;
        arg0->anim = 7;
        arg0->animFrame = ((Sub8013DE4C *)arg0->animTable)->unk1C;
    }
}
