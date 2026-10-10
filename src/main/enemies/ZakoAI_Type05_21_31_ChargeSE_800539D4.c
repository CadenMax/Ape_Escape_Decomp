#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

// ZakoAI types 0x05/0x21/0x31: SE 0xA1 once each time unkA8 turns positive (orbitAngle is the latch)
void ZakoAI_Type05_21_31_ChargeSE_800539D4(Zako *z) {
    if (z->unkA8 > 0) {
        if (z->orbitAngle == 0) {
            Obj_PlaySE_80055424(z, 0xA1);
            z->orbitAngle = 1;
        }
    } else if (z->orbitAngle != 0) {
        z->orbitAngle = 0;
    }
}
