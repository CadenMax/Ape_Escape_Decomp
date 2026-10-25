#include "ctx.h"
#include "zako.h"

// The handler for zako types 0x0C, 0x2A, 0x33, 0x53, 0x66, 0x6D, 0x6E, 0x72: D_800AF430_zakoHandlers[0x0C], [0x2A], [0x33], [0x53], [0x66], [0x6D], [0x6E], [0x72] all point here. It only sets the enemy up once (shadow size, turn speed, first animation frame) and does nothing else.
void ZakoAI_SetupOnly_80055348(Zako *z) {
    u16 frame;

    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->anim = 0;
        frame = z->animTable[0].start;
        z->flags.w |= 8;
        z->animFrame = frame;
    }
}
