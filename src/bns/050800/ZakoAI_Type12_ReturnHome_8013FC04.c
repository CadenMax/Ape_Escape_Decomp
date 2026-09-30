#include "ctx.h"
#include "zako.h"

extern int Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, int);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type12_ReturnHome_8013FC04(Zako *arg0) {
    if (Zako_MoveToPoint_80055738(arg0, arg0->homeX, arg0->homeY, arg0->homeZ, 0xA) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
}
