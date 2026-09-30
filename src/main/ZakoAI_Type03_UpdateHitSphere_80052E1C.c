#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AD;
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

// ZakoAI type 0x03: hit-sphere each frame; on result 6 enters state 6 (stunned, SE 0x5F, countdown from debug 'value 3' or 0x32)
void ZakoAI_Type03_UpdateHitSphere_80052E1C(Zako *arg0) {
    s32 temp;
    s32 var_a1;

    temp = Zako_PopHitResult_8005830C(arg0, 0);
    if (temp == 6) {
        arg0->state = temp;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        arg0->flags.w &= ~0x10000;
        arg0->unkA8 = 0x140;
        Obj_PlaySE_80055424(arg0, 0x5F);
        var_a1 = 0x32;
        if (D_800E78AD != 0) {
            var_a1 = D_800E78AD;
        }
        Obj_Countdown_800558AC(arg0, var_a1);
    }
    arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x78, (s16)arg0->posX, (s16) (arg0->posY - (arg0->viewRadius >> 1)), (s16)arg0->posZ, arg0->attack, arg0->collFlags);
}
