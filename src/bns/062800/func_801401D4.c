#include "ctx.h"
#include "zako.h"

extern void func_80052600(Zako *);

void func_801401D4(Zako *arg0) {
    arg0->prevAnim = arg0->anim;
    func_80052600(arg0);
}
