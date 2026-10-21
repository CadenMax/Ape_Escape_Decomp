#include "ctx.h"
#include "zako.h"

// Each frame: an attack hit (contact kind 0xB; the Stun Club gives 0xB, walking into Spike gives 6, runtime
// evidence/exp-zako-attacklatch.json.gz) sets status = 2 when flags bit 15 is set and the latch is not (flags&0x28000 == 0x8000)
// else 0, clears the contact if already latched, and latches flags bit 17 (attackLatch); no contact or another kind
// clears status and the latch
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
