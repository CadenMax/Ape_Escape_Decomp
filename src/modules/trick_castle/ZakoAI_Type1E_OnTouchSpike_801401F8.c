#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);

// Touching Spike (contact kind 6): state 8, anim 0xA, SE 0xB5. In game the knight stands still flashing for
// about 120 ticks; it is no easier to hit then, and Spike is hurt by the touch whether or not this runs.
int ZakoAI_Type1E_OnTouchSpike_801401F8(Zako *z) {
    if ((z->contact >> 0x1C) == 6) {
        z->state = 8;
        z->anim = 0xA;
        z->animFrame = z->animTable[0x14];
        Obj_PlaySE_80055424(z, 0xB5);
    }
}
