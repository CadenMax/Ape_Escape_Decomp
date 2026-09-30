#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

// // ZakoAI type 0x05: SE 0xA1 once each time unkA8 turns positive (orbitAngle is the latch)
void ZakoAI_Type05_ChargeSE_800539D4(Zako *arg0) {
    if (arg0->unkA8 > 0) {
        if (arg0->orbitAngle == 0) {
            Obj_PlaySE_80055424(arg0, 0xA1);
            arg0->orbitAngle = 1;
        }
    } else if (arg0->orbitAngle != 0) {
        arg0->orbitAngle = 0;
    }
}
