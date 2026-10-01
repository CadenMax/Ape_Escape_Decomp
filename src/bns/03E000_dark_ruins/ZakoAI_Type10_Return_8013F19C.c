#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void ZakoAI_Type10_KeepAboveGround_8013F17C(Zako *);

void ZakoAI_Type10_Return_8013F19C(Zako *self) {
    s16 x;

    x = self->homeX + ((func_8002FC40(self->orbitAngle) * self->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(self, x, self->posY,
                      (s16) (self->homeZ + ((func_8002FB70(self->orbitAngle) * self->areaRadius) >> 12)),
                      0x14) != 0) {
        self->state = 1;
        Obj_Countdown_800558AC(self, 0x1E);
    }
    Zako_ReturnToHomeY_80055BBC(self, 8);
    ZakoAI_Type10_KeepAboveGround_8013F17C(self);
}
