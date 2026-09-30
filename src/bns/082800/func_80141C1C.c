#include "ctx.h"
#include "zako.h"

extern int Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, int);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void func_80141BB0(Zako *);

void func_80141C1C(Zako *arg0) {
    if (Zako_MoveToPoint_80055738(arg0, arg0->homeX, arg0->homeY, arg0->homeZ, 0xA) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
        return;
    }
    func_80141BB0(arg0);
}
