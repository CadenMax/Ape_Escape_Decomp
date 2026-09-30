#include "ctx.h"
#include "zako.h"

void func_80052BE8(Zako *arg0) {
    if ((arg0->contact >> 28) == 0xB) {
        if ((arg0->flags.w & 0x28000) == 0x8000) {
            arg0->unk5E = 2;
        } else {
            arg0->unk5E = 0;
        }
        if ((arg0->flags.w >> 17) & 1) {
            arg0->contact = 0;
        }
        arg0->flags.w |= 0x20000;
    } else {
        arg0->unk5E = 0;
        arg0->flags.w &= ~0x20000;
    }
}
