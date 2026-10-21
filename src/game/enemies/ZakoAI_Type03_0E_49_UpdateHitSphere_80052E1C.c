#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AD_zakoValue3;
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

// ZakoAI types 0x03/0x0E/0x49: radius 0x78 hit sphere each frame; on result 6 (its sphere touched a body) enters state 6 (slides back from unkA8 0x140, SE 0x5F, countdown from debug 'value 3' or 0x32 for the run-away state 7)
void ZakoAI_Type03_0E_49_UpdateHitSphere_80052E1C(Zako *z) {
    s32 result;
    s32 timer;

    result = Zako_PopHitResult_8005830C(z, 0);
    if (result == 6) {
        z->state = result;
        z->anim = 0;
        z->animFrame = *z->animTable;
        z->flags.w &= ~0x10000;
        z->unkA8 = 0x140;
        Obj_PlaySE_80055424(z, 0x5F);
        timer = 0x32;

        if (D_800E78AD_zakoValue3 != 0) {
            timer = D_800E78AD_zakoValue3;
        }

        Obj_Countdown_800558AC(z, timer);
    }

    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x78, (s16)z->posX, (s16) (z->posY - (z->height >> 1)), (s16)z->posZ, z->attack, z->collFlags);
}
