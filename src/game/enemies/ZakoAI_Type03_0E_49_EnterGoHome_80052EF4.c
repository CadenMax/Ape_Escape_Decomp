#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AD_zakoValue3[];
extern void Obj_Countdown_800558AC(Zako *, s32);

// ZakoAI types 0x03/0x0E/0x49: enter state 5 (return home) with countdown D_800E78AD_zakoValue3 or 0x32
void ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(Zako *z) {
    s32 timer;

    z->state = 5;
    z->anim = 0;
    z->animFrame = z->animTable[0];
    timer = 0x32;

    if (D_800E78AD_zakoValue3[0] != 0) {
        timer = D_800E78AD_zakoValue3[0];
    }

    Obj_Countdown_800558AC(z, timer);
}
