#include "ctx.h"
#include "zako.h"

// Each frame: an attack hit (contact kind 0xB; the Stun Club gives 0xB, walking into Spike gives 6, runtime
// evidence/exp-zako-attacklatch.json) sets status = 2 on its first frame (flags&0x28000 == 0x8000) else 0 and
// latches flags bit 17 (attackLatch); any other contact clears status and the latch
void Zako_UpdateAttackLatch_80052BE8(Zako *z) {
    if ((z->contact >> 28) == 0xB) {
        if ((z->flags.w & 0x28000) == 0x8000) {
            z->status = 2;
        } else {
            z->status = 0;
        }
        if ((z->flags.w >> 17) & 1) {
            z->contact = 0;
        }
        z->flags.w |= 0x20000;
    } else {
        z->status = 0;
        z->flags.w &= ~0x20000;
    }
}
