#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_80140300(Zako *);

void ZakoAI_Type10_ReturnToOrbit_80140320(Zako *arg0) {
    s16 x;
    s16 z;

    x = arg0->homeX + ((func_8002FC40(arg0->orbitAngle) * arg0->areaRadius) >> 12);
    z = arg0->homeZ + ((func_8002FB70(arg0->orbitAngle) * arg0->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(arg0, x, arg0->posY, z, 0x14) != 0) {
        arg0->state = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    Zako_ReturnToHomeY_80055BBC(arg0, 8);
    ZakoAI_Type10_KeepAboveGround_80140300(arg0);
}
