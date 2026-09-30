#include "ctx.h"
#include "zako.h"

extern void func_80055694(Zako *a0, s32 a1, s32 a2);

void func_80053BF8(Zako *arg0) {
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = arg0->animTable[0];
    func_80055694(arg0, 8, 0);
}
