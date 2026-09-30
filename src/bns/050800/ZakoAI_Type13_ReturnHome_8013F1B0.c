#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(Zako *, s32);

void ZakoAI_Type13_ReturnHome_8013F1B0(Zako *arg0) {
    s16 x;

    x = (u16)arg0->homeX + ((func_8002FC40(arg0->orbitAngle) * arg0->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(arg0, x, (s16)arg0->posY,
                      (s16) ((u16)arg0->homeZ + ((func_8002FB70(arg0->orbitAngle) * arg0->areaRadius) >> 12)),
                      0x14) != 0) {
        arg0->state = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    Zako_ReturnToHomeY_80055BBC(arg0, 8);
    Zako_MoveAboveGround_80056400(arg0, 0x14);
}
