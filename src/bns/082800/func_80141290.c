#include "ctx.h"
#include "zako.h"

extern void func_80052058(Zako *arg0, s32 arg1);

void func_80141290(Zako *arg0) {
    func_80052058(arg0, 6);
    arg0->unk8F = 0;
}
