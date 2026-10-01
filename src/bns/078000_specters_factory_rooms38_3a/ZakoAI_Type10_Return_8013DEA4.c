#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s16);
extern s32 func_8002FB70(s16);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_8013DE84(Zako *);

void ZakoAI_Type10_Return_8013DEA4(Zako *z) {
    u16 x;

    x = z->homeX + ((func_8002FC40(z->orbitAngle) * z->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(z, (s16) x, z->posY,
                      (s16) (z->homeZ + ((func_8002FB70(z->orbitAngle) * z->areaRadius) >> 12)),
                      0x14) != 0) {
        z->state = 1;
        Obj_Countdown_800558AC(z, 0x1E);
    }
    Zako_ReturnToHomeY_80055BBC(z, 8);
    ZakoAI_Type10_KeepAboveGround_8013DE84(z);
}
