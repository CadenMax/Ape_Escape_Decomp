#include "ctx.h"
#include "zako.h"

extern void func_8013F984(Zako *arg0);

void func_8013FB40(Zako *arg0) {
    if (arg0->unkCF == 4) {
        func_8013F984(arg0);
        arg0->unkCF = 0;
    }
}
