#include "ctx.h"
#include "zako.h"

// // Each frame: a Spike contact (kind 0xB) sets status = 2 on its first frame (flags&0x28000 == 0x8000) else 0 and latches flags bit 17; no contact clears status and bit 17
void Zako_UpdateSpikeContact_80052BE8(Zako *arg0) {
    if ((arg0->contact >> 28) == 0xB) {
        if ((arg0->flags.w & 0x28000) == 0x8000) {
            arg0->status = 2;
        } else {
            arg0->status = 0;
        }
        if ((arg0->flags.w >> 17) & 1) {
            arg0->contact = 0;
        }
        arg0->flags.w |= 0x20000;
    } else {
        arg0->status = 0;
        arg0->flags.w &= ~0x20000;
    }
}
