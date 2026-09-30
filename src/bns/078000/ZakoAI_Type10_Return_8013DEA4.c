#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_8013DE84(Zako *);

void ZakoAI_Type10_Return_8013DEA4(Zako *arg0) {
    u16 x;

    x = arg0->homeX + ((func_8002FC40(arg0->orbitAngle) * arg0->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(arg0, (s16) x, arg0->posY,
                      (s16) (arg0->homeZ + ((func_8002FB70(arg0->orbitAngle) * arg0->areaRadius) >> 12)),
                      0x14) != 0) {
        arg0->state = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    Zako_ReturnToHomeY_80055BBC(arg0, 8);
    ZakoAI_Type10_KeepAboveGround_8013DE84(arg0);
}
