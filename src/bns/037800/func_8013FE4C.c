#include "ctx.h"
#include "zako.h"

extern void func_80052058(Zako *, int);

void func_8013FE4C(Zako *arg0) {
    func_80052058(arg0, 0x52);
    arg0->state = 6;
    arg0->anim = 3;
    arg0->animFrame = arg0->animTable[6];
}
