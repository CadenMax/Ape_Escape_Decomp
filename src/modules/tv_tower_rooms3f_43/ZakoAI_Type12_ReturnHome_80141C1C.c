#include "ctx.h"
#include "zako.h"

extern int Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, int);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type12_TurnStep_80141BB0(Zako *);

void ZakoAI_Type12_ReturnHome_80141C1C(Zako *z) {
    if (Zako_MoveToPoint_80055738(z, z->homeX, z->homeY, z->homeZ, 0xA) == 0) {
        Obj_ApplyVelocity_80055510(z);
        return;
    }

    ZakoAI_Type12_TurnStep_80141BB0(z);
}
