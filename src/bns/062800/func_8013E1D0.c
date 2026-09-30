#include "ctx.h"
#include "zako.h"

extern void func_80052600(Zako *);

void func_8013E1D0(Zako *obj) {
    obj->prevAnim = obj->anim;
    func_80052600(obj);
}
